/*
 * Copyright (C) 2025 Elite Semiconductor Microelectronics Technology Inc
 * All rights reserved.
 *
 */

/**
 * @file demo_wmbus_phy_main.c
 * @brief Example application demonstrating WMBus PHY TX/RX using WISE Radio WMBus API.
 *
 * @ingroup WISE_EXAMPLE_APP_WMBUS
 *
 * This example demonstrates a Wireless M-Bus (WMBus) PHY demo based on:
 * - WISE Radio WMBus API (PHY control / TX / RX)
 * - WMBus crypto helper (key setup)
 * - WMBus frame helper (frame build and parsing)
 *
 * The demo supports two roles selected at build time:
 * - Meter role   (define WMBUS_DEMO_PHY_METER)
 * - Collector role (default if WMBUS_DEMO_PHY_METER is not defined)
 *
 * High-level behavior:
 * - Meter:
 *   - Periodically sends a report frame every @ref METER_REPORT_INTERVAL
 *   - After TX done, enters one-shot RX to wait for collector response
 *   - Times out after @ref METER_RESP_TIMEOUT if no valid response is received
 *
 * - Collector:
 *   - Continuously listens in one-shot RX mode
 *   - On receiving a valid meter report, waits @ref COLLECTOR_ACK_TIME then sends a response
 *   - Restarts RX for next frame
 *
 * Shell:
 * - A UART shell is initialized for consistency with other demos. No explicit
 *   shell commands are registered in this snippet.
 *
 * @note This demo uses non-blocking TX mode via ::wise_radio_set_tx_io_mode().
 * @note RX buffer pool must be provided to radio driver via ::wise_radio_set_buffer().
 */

#include <stdio.h>
#include <stdbool.h>
#include <errno.h>

#include "wise.h"
#include "util.h"
#include "wise_core.h"
#include "wise_gpio_api.h"
#include "wise_tick_api.h"
#include "wise_uart_api.h"
#include "wise_sys_api.h"
#include "wise_radio_wmbus_api.h"
#include "wise_wutmr_api.h"

#include "wise_shell_v2/src/shell.h"
#include "demo_app_common.h"

#include "wise_wmbus_crypto.h"
#include "wmbus_helper.h"

/**
 * @defgroup WISE_EXAMPLE_APP_WMBUS WMBus PHY Example App
 * @ingroup WISE_EXAMPLE_APP
 * @brief Example application: WMBus PHY demo (meter/collector) using WISE Radio WMBus API.
 *
 * This demo uses the following modules:
 * - @ref WISE_RADIO_WMBUS_APIs for WMBus PHY TX/RX control
 * - @ref WISE_RADIO           for event callback and RX buffer handling
 * - WMBus crypto helper (wise_wmbus_crypto_*) for key initialization
 * - WMBus helper (wmbus_setup_* / wmbus_dump_frame_info) for frame build/parse
 * - @ref WISE_TICK for timing and timeout management
 * - @ref WISE_CORE for task and scheduler helpers (wise_create_task / wise_schlr_add_periodical)
 *
 * @{
 */
#define DEMO_APP_PROMPT             "WMBUS> "
#define WMBUS_RADIO_INTF            0   /**< Radio interface index used by this demo. */
#define WMBUS_RF_BUFFER_LEN         768 /**< Radio driver buffer pool size in bytes. */

#ifdef WMBUS_DEMO_PHY_METER_PD
#define METER_REPORT_INTERVAL       5000//15000
#else
#define METER_REPORT_INTERVAL       3000//5000 /**< Meter periodic report interval in milliseconds. */
#endif

#define METER_RESP_TIMEOUT          17 	/**< Meter response wait timeout in milliseconds. */
#define COLLECTOR_ACK_TIME          1    /**< Collector ACK response delay in milliseconds. */

#define WMBUS_TX_BUF_LEN            256  /**< Local   TX frame buffer length in bytes. */
#define WMBUS_RX_BUF_LEN            256  /**< Local RX frame buffer length in bytes. */

#define DEMO_GPIO_PIN_1             10 /**< GPIO pin index used as output (pin ). */
#define DEMO_GPIO_PIN_2             11 /**< GPIO pin index used as output (pin ). */
#define DEMO_GPIO_PIN_3              3 /**< GPIO pin index used as output (pin ). */
#define DEMO_GPIO_PIN_4              4 /**< GPIO pin index used as output (pin ). */
/**
 * @brief Meter state machine states.
 */
enum
{
    E_MTR_STAT_IDLE = 0,        /**< Idle state, waiting for report request. */
    E_MTR_STAT_REPORTING,       /**< TX started, waiting TX done event. */
    E_MTR_STAT_WAITING_RESP,    /**< RX started, waiting for response frame or timeout. */
};

/** @brief Radio buffer pool storage for WMBus PHY radio. */
uint8_t wmbusRFBufferPool[WMBUS_RF_BUFFER_LEN];

/** @brief Radio buffer descriptor passed to radio driver via ::wise_radio_set_buffer(). */
WISE_RADIO_BUFFER_T wmbusRFBuffer = {WMBUS_RF_BUFFER_LEN, (uint32_t)wmbusRFBufferPool};

/** @brief Local TX frame buffer (frame builder writes into this buffer). */
static uint8_t mbusTxBuffer[WMBUS_TX_BUF_LEN];

/** @brief Local RX frame buffer (copies from radio buffer). */
static uint8_t mbusRxBuffer[WMBUS_RX_BUF_LEN];

/**
 * @brief Build-time role selection.
 *
 * If WMBUS_DEMO_PHY_METER is defined, role is meter; otherwise collector.
 */
#if (defined WMBUS_DEMO_PHY_METER) || (defined WMBUS_DEMO_PHY_METER_PD)
const wmbus_role_t wmbusRole = WMBUS_ROLE_METER;
#elif (defined WMBUS_DEMO_PHY_OTHER)
const wmbus_role_t wmbusRole = WMBUS_ROLE_OTHER;
#endif

/** @brief WMBus PHY mode selected for this demo. */
#ifdef WMBUS_DEMO_PHY_METER_PD
const wmbus_mode_t wmbusMode = WMBUS_MODE_T1;//WMBUS_MODE_T1;
#else
const wmbus_mode_t wmbusMode = WMBUS_MODE_T2;
#endif

/** @brief Demo AES key used by WMBus crypto helper. */
static const uint8_t cryptoKey[] = {
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
    0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff
};

/** @brief Human-readable mode names for logging. */
static const int8_t* WMBUS_MODE_STR[] = {"S1", "S2", "T1", "T2", "C1", "C2", "R2"};

/** @brief Human-readable role names for logging. */
static const int8_t* WMBUS_ROLE_STR[] = {"COLLECTOR", "METER"};

/** @brief Meter state machine variable. */
static uint8_t meterState = E_MTR_STAT_IDLE;

/** @brief Meter response RX start tick (used for timeout check). */
static uint32_t meterRxStartTime = 0;

/** @brief Set by periodic scheduler to request a meter report TX. */
static uint8_t reportRequest = 0;

/** @brief Set when meter TX finishes (TX_DONE or TX_ERR). */
static uint8_t reportFinished = 0;

/** @brief Set when a frame is received (RX_FRAME or RX_ERR). */
static uint8_t frameReceived = 0;
static uint8_t frameSyncDetected = 0;

/** @brief RX frame metadata returned by ::wise_radio_get_rx_frame_info(). */
static WISE_RX_META_T rxFrameMeta = {0};

/** @brief WMBus accessibility field used by helper frame builder. */
WMBUS_accessibility_t wmbusAccessbility = WMBUS_ACCESSIBILITY_LIMITED_ACCESS;

static uint8_t biDirectionMode = 0;

/** @brief WMBus access number (incremented each TX). */
uint8_t accessNumber = 0U;

/* Forward declarations */
static void _setup_wmbus_demo_meter(void);
static void _meter_report_timer(void *pData);
static void _meter_proc(void *pData);
static void _wmbus_meter_report(void);
static void _meter_power_saving_proc();
static void _meter_power_saving_proc_T2();

static void _setup_wmbus_demo_collector(void);
static void _collector_proc(void);
static void _collector_response(void);

void my_io_set(uint8_t pin_idx, GPIO_STATUS status);

typedef enum {
	GIO_FUN_TX_RX_EN      = 0,
	GIO_FUN_TX_DATA_START = 2,
	GIO_FUN_RX_SYNC_WORD  = 6,
} GPIO_GIO_FUN;
/* ========================================================================== */
/* Radio Event Callback                                                       */
/* ========================================================================== */
#define MEAS_T2			0
#define MEAS_TX_ONLY	1
#define MEAS_RX_ONLY	2
#define MEAS_SLP_ONLY	3
#define MEAS_IDLE		4
#define MEAS_TYPE		MEAS_T2
/**
 * @brief Radio event callback  for WMBus PHY demo.
 *
 * RX events:
 * - On RX_FRAME: read RX frame info and copy payload to @ref mbusRxBuffer
 * - On RX_ERR  : mark frameReceived and release RX frame
 *
 * TX events:
 * - On TX_DONE/TX_ERR: for meter role, sets @ref reportFinished
 *
 * @param[in] evt Bitmask of radio events.
 *
 * @note This callback always calls ::wise_radio_release_rx_frame() when RX_FRAME
 *       or RX_ERR occurs.
 * @note RX payload is copied only when @ref rxFrameMeta.valid is true.
 */
static void radioWMbusEventCb(WISE_RADIO_EVT_T evt)
{
//	if(evt & WISE_RADIO_EVT_RX_SYNC_WORD)
//	{
//		//frameSyncDetected = 1;
//		my_io_set(DEMO_GPIO_PIN_1, 1);
//	}

    if ((evt & WISE_RADIO_EVT_RX_FRAME) || (evt & WISE_RADIO_EVT_RX_ERR) )
    {
        uint32_t bufAddr = 0;

        if (evt & WISE_RADIO_EVT_RX_FRAME)
        {
            if (WISE_SUCCESS == wise_radio_get_rx_frame_info(WMBUS_RADIO_INTF, &bufAddr, &rxFrameMeta))
            {
                if (rxFrameMeta.valid) {
                    memcpy((void *)mbusRxBuffer, (void *)bufAddr, rxFrameMeta.data_len);
                }
            }
        }
       // my_io_set(DEMO_GPIO_PIN_1, 0);
        frameReceived = 1;
        wise_radio_release_rx_frame(WMBUS_RADIO_INTF);
    }

    if ((evt & WISE_RADIO_EVT_TX_DONE) || (evt & WISE_RADIO_EVT_TX_ERR))
    {
#ifdef WMBUS_DEMO_PHY_METER
        reportFinished = 1;
        //my_io_set(DEMO_GPIO_PIN_1, 0);	//marc, TX DONE
#endif
    }
}

void my_gpio_setup(void)
{
    WISE_GPIO_CFG_T pinConfig;
    WISE_GPIO_INT_CFG_T gpioIntConfig;

    demo_app_common_init();
    app_shell_init(DEMO_APP_PROMPT);

    /* wise_gpio_init() is already called in system global init. */

    /* Configure a GPIO pin as output using integrated configuration. */
    pinConfig.pin_idx = DEMO_GPIO_PIN_1;
    pinConfig.mode = MODE_GPIO;
    pinConfig.direction = GPIO_DIR_OUTPUT;
    pinConfig.int_en = GPIO_INT_DISABLE;
    pinConfig.int_type = GPIO_INT_TYPE_NONE;

    wise_gpio_cfg(&pinConfig);

    /* Configure a GPIO pin as output using integrated configuration. */
   pinConfig.pin_idx = DEMO_GPIO_PIN_2;
   pinConfig.mode = MODE_GPIO;
   pinConfig.direction = GPIO_DIR_OUTPUT;
   pinConfig.int_en = GPIO_INT_DISABLE;
   pinConfig.int_type = GPIO_INT_TYPE_NONE;

   wise_gpio_cfg(&pinConfig);

    /*Debug port*/
#if  0
    GPIO_DBG_CFG_INFO gpio_dbg_cfg = {0};
    gpio_dbg_cfg.pin_idx = DEMO_GPIO_PIN_2;
    gpio_dbg_cfg.dbg_target_idx = 19;	//ANCTL:19
    gpio_dbg_cfg.signal_idx  = 3;
	gpio_dbg_cfg.dbg_bus_idx = 3;

    pinConfig.pin_idx = gpio_dbg_cfg.pin_idx;
	pinConfig.mode = MODE_DEBUG;
	pinConfig.direction = GPIO_DIR_OUTPUT;
	pinConfig.int_en = GPIO_INT_DISABLE;
	pinConfig.int_type = GPIO_INT_TYPE_NONE;

	wise_gpio_cfg(&pinConfig);
	//gpio dbg setting does not support API layers
	hal_intf_gpio_set_debug_bus(&gpio_dbg_cfg);

	gpio_dbg_cfg.pin_idx = DEMO_GPIO_PIN_3;
	gpio_dbg_cfg.dbg_target_idx = 19;	//ANCTL:19
	gpio_dbg_cfg.signal_idx  = 4;
	gpio_dbg_cfg.dbg_bus_idx = 3;

	pinConfig.pin_idx = gpio_dbg_cfg.pin_idx;
	pinConfig.mode = MODE_DEBUG;
	pinConfig.direction = GPIO_DIR_OUTPUT;
	pinConfig.int_en = GPIO_INT_DISABLE;
	pinConfig.int_type = GPIO_INT_TYPE_NONE;

	wise_gpio_cfg(&pinConfig);
	//gpio dbg setting does not support API layers
	hal_intf_gpio_set_debug_bus(&gpio_dbg_cfg);
#else
	GPIO_GIO_CFG_INFO gpio_gio_cfg = {.pin_idx = DEMO_GPIO_PIN_3,
	                                  .gio_fun = GIO_FUN_TX_RX_EN};	//GIO_FUN_TX_RX_EN

	WISE_GPIO_CFG_T gpio_cfg = {.pin_idx   = DEMO_GPIO_PIN_3,
								.mode      = MODE_PERI_2,
								.direction = GPIO_DIR_OUTPUT,
								.int_en    = 0,
								.int_type  = 0};
	wise_gpio_cfg(&gpio_cfg);
	//gpio gio setting does not support API layers
	hal_intf_gpio_set_gio_fun(&gpio_gio_cfg);

	gpio_gio_cfg = (GPIO_GIO_CFG_INFO){.pin_idx = DEMO_GPIO_PIN_4,
	                                   .gio_fun = GIO_FUN_RX_SYNC_WORD};

	gpio_cfg = (WISE_GPIO_CFG_T){.pin_idx   = DEMO_GPIO_PIN_4,
	                             .mode      = MODE_PERI_2,
	                             .direction = GPIO_DIR_OUTPUT,
	                             .int_en    = 0,
	                             .int_type  = 0};
	wise_gpio_cfg(&gpio_cfg);
	//gpio gio setting does not support API layers
	hal_intf_gpio_set_gio_fun(&gpio_gio_cfg);
#endif

//	my_io_set(DEMO_GPIO_PIN_1, 1);
//	my_io_set(DEMO_GPIO_PIN_2, 0);

	my_io_set(DEMO_GPIO_PIN_1, 0);
	my_io_set(DEMO_GPIO_PIN_2, 0);
}

void my_reg_field_write_by_mask(uint32_t regAddr, uint32_t fieldMask, uint32_t fieldVal)
{
    uint32_t shift = __builtin_ctz(fieldMask);  // lowest set bit position in mask
    uint32_t regdat = REG_R32(regAddr);
    regdat = (regdat & ~fieldMask) | ((fieldVal << shift) & fieldMask);
    REG_W32(regAddr, regdat);
}

void my_reg_field_write_by_bits(uint32_t regAddr, uint8_t lsb, uint8_t msb, uint32_t fieldVal)
{
    uint32_t fieldMask = ((1 << (msb - lsb + 1)) - 1) << lsb;
    uint32_t regdat = REG_R32(regAddr);
    regdat = (regdat & ~fieldMask) | ((fieldVal << lsb) & fieldMask);
    REG_W32(regAddr, regdat);
}

void my_config(void)
{
#if 0	//DCDC Bypass
	     uint32_t regdat = REG_R32(0x40011A14);
	     printf("regdat=%08X\r\n", regdat);
	     regdat = (regdat & ~0xFFFFFFFC) | 0x01;	//DCDC Bypass ==> digital will bypass DCDC when sleep state
	     printf("regdat=%08X\r\n", regdat);
	     REG_W32(0x40011A14, regdat);

        my_reg_field_write_by_mask(0x40011A14, 0x00000003, 0x01);
#endif

#if 0	//PMU_CONFIG_2
        printf("0x40011A14,regdat=%08X\r\n", REG_R32(0x40011A14));
        printf("0x40011A10,regdat=%08X\r\n", REG_R32(0x40011A10));
        my_reg_field_write_by_bits(0x40011A10, 12, 15, 0);
        printf("0x40011A10,regdat=%08X\r\n", REG_R32(0x40011A10));
#endif
}

void my_io_set(uint8_t pin_idx, GPIO_STATUS status)
{
	if(DEMO_GPIO_PIN_2 == pin_idx)
		return;

	wise_gpio_write(pin_idx, status);
}

void my_delay_ms(uint16_t ms)
{
    #if 0
    wise_tick_delay_ms(ms);
    #else
    uint32_t startTick = wise_wutmr_get_counter();
    while(1)
    {
		if ((wise_wutmr_get_counter() - startTick) >= wise_wutmr_ms_to_clk(ms))
		{
			break;
		}
    }
    #endif

}

void my_delay_1ms(void)
{
    volatile uint32_t i;
    for (i = 0; i < 3333; i++);
}
/* ========================================================================== */
/* Main                                                                       */
/* ========================================================================== */

/**
 * @brief Main entry of the WMBus PHY demo application.
 *
 * Flow:
 * 1. Initialize demo environment and shell
 * 2. Initialize WMBus radio interface and register event callback
 * 3. Provide RF buffer pool and set TX IO mode to non-blocking
 * 4. Initialize WMBus crypto module and set crypto key
 * 5. Configure WMBus PHY role/mode and set TX power
 * 6. Start meter or collector demo task(s) based on build role macro
 *
 * The application then runs the background processing loop ::wise_main_proc().
 */
void main(void)
{
    demo_app_common_init();
    app_shell_init(DEMO_APP_PROMPT);

    wise_radio_wmbus_init(WMBUS_RADIO_INTF);
    wise_radio_set_evt_callback(WMBUS_RADIO_INTF, radioWMbusEventCb);
    wise_radio_set_buffer(WMBUS_RADIO_INTF, &wmbusRFBuffer);

#if (defined WMBUS_DEMO_PHY_METER_PD) || (defined WMBUS_DEMO_PHY_OTHER)
    wise_radio_set_tx_io_mode(WMBUS_RADIO_INTF, CORE_IO_BLOCKING);
#else
    wise_radio_set_tx_io_mode(WMBUS_RADIO_INTF, CORE_IO_NONBLOCKING);
#endif
    my_gpio_setup(); //Marc

    wise_wmbus_crypto_init();
    wise_wmbus_crypto_set_key(cryptoKey);

    if((wmbusMode == WMBUS_MODE_S2) || (wmbusMode == WMBUS_MODE_T2) || (wmbusMode == WMBUS_MODE_C2) || (wmbusMode == WMBUS_MODE_R2))
        biDirectionMode = 1;

    //I = 3.3mA
    wise_radio_wmbus_set_mode(WMBUS_RADIO_INTF, wmbusRole, wmbusMode);
    //I = 5.2mA
    wise_radio_wmbus_set_max_frame_len(WMBUS_RADIO_INTF, 30);
   // wise_radio_set_tx_pwr(WMBUS_RADIO_INTF, 127);

    wise_radio_set_tx_pwr(WMBUS_RADIO_INTF, 27);
    printf("Start WMbus %s-%s\n", WMBUS_MODE_STR[wmbusMode], WMBUS_ROLE_STR[wmbusRole]);

#ifdef WMBUS_DEMO_PHY_METER
    //_setup_wmbus_demo_meter();
#elif defined WMBUS_DEMO_PHY_OTHER
    _setup_wmbus_demo_collector();
#endif

#if MEAS_TYPE == MEAS_RX_ONLY
    wise_radio_mbus_rx_start(WMBUS_RADIO_INTF, RADIO_RX_CONTINUOUS);
#elif MEAS_TYPE == MEAS_SLP_ONLY

#endif

    my_config();

    while (1) {
    	if(wmbusRole == WMBUS_ROLE_OTHER)
    	{
    		wise_main_proc();
    	}
    	else
    	{
#if MEAS_TYPE == MEAS_T21
    		_meter_power_saving_proc_T2();
    		//_meter_power_saving_proc();
#elif MEAS_TYPE == MEAS_TX_ONLY
    		reportFinished = 0;
			_wmbus_meter_report();
			while (!reportFinished) __NOP();
#elif MEAS_TYPE == MEAS_RX_ONLY

#elif MEAS_TYPE == MEAS_SLP_ONLY
			wise_system_sleep(0);
			//my_delay_ms(5000);
#else
//    		reportFinished = 0;
//			_wmbus_meter_report();
//			while (!reportFinished) __NOP();
			my_delay_ms(1000);
			__NOP();
#endif
    	}
#ifdef WMBUS_DEMO_PHY_METER_PD
        _meter_power_saving_proc();
#endif
    }
}

/* ======================= Meter related functions ======================= */

/**
 * @brief Build and transmit a WMBus meter report frame.
 *
 * Frame is built into @ref mbusTxBuffer by ::wmbus_setup_tx_frame() and then
 * transmitted by ::wise_radio_wmbus_tx_frame().
 *
 * Side effects:
 * - Clears @ref reportFinished before sending
 * - Increments @ref accessNumber after sending
 */
void _wmbus_meter_report(void)
{
    uint16_t frameLen = 0;
    memset(mbusTxBuffer, 0, WMBUS_TX_BUF_LEN);
    frameLen = wmbus_setup_tx_frame(mbusTxBuffer, accessNumber, wmbusAccessbility, true, false);
    //debug_print("frameLen=%d\n", frameLen);
    reportFinished = 0;
    wise_radio_wmbus_tx_frame(WMBUS_RADIO_INTF, mbusTxBuffer, frameLen);
    accessNumber++;
}

/**
 * @brief Meter task procedure implementing a simple state machine.
 *
 * State behavior:
 * - IDLE:
 *   - When @ref reportRequest is set, send a report and switch to REPORTING
 * - REPORTING:
 *   - When @ref reportFinished is set, start one-shot RX and switch to WAITING_RESP
 * - WAITING_RESP:
 *   - When @ref frameReceived is set:
 *     - If frame valid, dump frame info and go back to IDLE
 *     - If invalid, clear @ref frameReceived and keep waiting (until timeout)
 *   - If timeout exceeds @ref METER_RESP_TIMEOUT, stop RX and return to IDLE
 *
 * @param[in] pData Task context pointer (unused).
 */
void _meter_proc(void *pData)
{
    (void)pData;

    switch (meterState)
    {
        case E_MTR_STAT_IDLE:
            if (reportRequest)
            {
                static uint32_t reportCount = 0;
                uint32_t now = wise_get_tu();

                meterState = E_MTR_STAT_REPORTING;
                reportRequest = 0;
                reportFinished = 0;
                my_io_set(DEMO_GPIO_PIN_1, 1);	//marc, TX TRIG
                _wmbus_meter_report();

                wise_log_time_info(now);
                debug_print("WMbus meter report %lu\n", ++reportCount);
            }
            break;

        case E_MTR_STAT_REPORTING:
            if (reportFinished)
            {
                frameReceived = 0;

                if(biDirectionMode)
                {
                    meterState = E_MTR_STAT_WAITING_RESP;
                    meterRxStartTime = wise_tick_get_counter();
                    my_io_set(DEMO_GPIO_PIN_1, 1);	//marc, RX TRIG
                    wise_radio_mbus_rx_start(WMBUS_RADIO_INTF, RADIO_RX_ONE_SHOT);
                }
                else
                {
                    meterState = E_MTR_STAT_IDLE;
                	//meterState = E_MTR_STAT_SLEEP;
                }
            }
            break;

        case E_MTR_STAT_WAITING_RESP:
            if (frameReceived)
            {
                uint32_t logTime = wise_get_tu();

                if (rxFrameMeta.valid)
                {
                    wise_log_time_info(logTime);
                    debug_print("received response rssi=%d\n", rxFrameMeta.rssi);
                    //wmbus_dump_frame_info(mbusRxBuffer, rxFrameMeta.data_len);

                    meterState = E_MTR_STAT_IDLE;
                   // meterState = E_MTR_STAT_SLEEP;
                }
                else {
                    frameReceived = 0;
                }
            }
            else
            {
                if ((wise_tick_get_counter() - meterRxStartTime) >= MS_TO_CLK(METER_RESP_TIMEOUT))
                {
                    uint32_t logTime = wise_get_tu();

                    wise_radio_rx_stop(WMBUS_RADIO_INTF);
                    my_io_set(DEMO_GPIO_PIN_1, 0);	//marc, RX TIMEOUT
                    wise_log_time_info(logTime);
                    debug_print("wait response timeout\n");

                    meterState = E_MTR_STAT_IDLE;
                    //meterState = E_MTR_STAT_SLEEP;
                }
            }
            break;
        default:
            meterState = E_MTR_STAT_IDLE;
            //meterState = E_MTR_STAT_SLEEP;
            break;
    };
}
static void _meter_power_saving_proc()
{
    uint32_t tickNow = wise_wutmr_get_counter();
    static uint32_t prevRptTick = 0;
    static uint32_t reportCount = 0;

    if(((prevRptTick == 0) && (reportCount == 0)) || (tickNow - prevRptTick) >= wise_wutmr_ms_to_clk(METER_REPORT_INTERVAL))
    {
        uint32_t nextRptTick = tickNow + wise_wutmr_ms_to_clk(METER_REPORT_INTERVAL);
        uint32_t sleepTick = 0;

        _wmbus_meter_report();
        prevRptTick = tickNow;

        tickNow = wise_wutmr_clk_to_ms(tickNow);
		wise_log_time_info(tickNow * 10);
		debug_print("WMbus meter report %lu\n", ++reportCount);

        sleepTick = nextRptTick - wise_wutmr_get_counter();
        wise_system_sleep(wise_wutmr_clk_to_ms(sleepTick) - 5); //wakeup 5ms earlier
    }
}

#define ENABLE_METER_LOG	0
static void _meter_power_saving_proc_T2()
{
    uint32_t tickNow = wise_wutmr_get_counter();
    static uint32_t prevRptTick = 0;
    static uint32_t reportCount = 0;

//#if ENABLE_METER_LOG
    uint32_t logTime = wise_get_tu();
//#endif

    if(((prevRptTick == 0) && (reportCount == 0)) || (tickNow - prevRptTick) >= wise_wutmr_ms_to_clk(METER_REPORT_INTERVAL))
    {
        uint32_t nextRptTick = tickNow + wise_wutmr_ms_to_clk(METER_REPORT_INTERVAL);
        uint32_t sleepTick = 0;

//        my_io_set(DEMO_GPIO_PIN_1, 0);
//		my_io_set(DEMO_GPIO_PIN_2, 0);
        //-------------------------------------------------------------------
        /* TX one packet (blocking mode, returns when TX complete) */
#if ENABLE_METER_LOG
        logTime = wise_get_tu();
#endif
        reportFinished = 0;
        _wmbus_meter_report();
        while (!reportFinished) __NOP();
#if ENABLE_METER_LOG
        wise_log_time_info(tickNow * 10);
		debug_print("WMbus meter report %lu\n", ++reportCount);
#endif
		debug_print("tx%lu\n", ++reportCount);
        //-------------------------------------------------------------------
        /* Open RX and wait for response or timeout */
#if ENABLE_METER_LOG
		logTime = wise_get_tu();
#endif
		//my_delay_ms(0);
		my_delay_1ms();
		//frameSyncDetected = 0;
		frameReceived = 0;
		uint32_t rxStartTick = wise_wutmr_get_counter();
		wise_radio_mbus_rx_start(WMBUS_RADIO_INTF, RADIO_RX_ONE_SHOT);
		//my_io_set(DEMO_GPIO_PIN_2, 1);
		while (1)
		{
			logTime = wise_get_tu();
			if(frameReceived)
			{
				//my_io_set(DEMO_GPIO_PIN_1, 0);
				debug_print("received\n");
				break;
			}

			if(frameSyncDetected == 0)
			{
				//my_io_set(DEMO_GPIO_PIN_2, 1);
				if ((wise_wutmr_get_counter() - rxStartTick) >= wise_wutmr_ms_to_clk(METER_RESP_TIMEOUT))
				{ /* RX TIMEOUT =================*/
	#if ENABLE_METER_LOG
					logTime = wise_get_tu();
	#endif
					wise_radio_rx_stop(WMBUS_RADIO_INTF);
	//#if ENABLE_METER_LOG
					my_io_set(DEMO_GPIO_PIN_2, 1);
					wise_log_time_info(logTime)

					;
					debug_print("wait response timeout\n");
	//#endif
					break;
				}
			}
		}
		//debug_print("frameSyncDetected=%d\n", frameSyncDetected);
		//my_io_set(DEMO_GPIO_PIN_2, 0);
		if (frameReceived && rxFrameMeta.valid)
		{ /* RX DONE =================*/
#if ENABLE_METER_LOG
			logTime = wise_get_tu();
			wise_log_time_info(logTime);
			debug_print("received response rssi=%d\n", rxFrameMeta.rssi);
			//wmbus_dump_frame_info(mbusRxBuffer, rxFrameMeta.data_len);
#else
			debug_print("rssi=%d\n", rxFrameMeta.rssi);
#endif
		}
		//my_io_set(DEMO_GPIO_PIN_1, 0);    /* RX DONE or TIMEOUT =================*/
		//-------------------------------------------------------------------
#if ENABLE_METER_LOG
		logTime = wise_get_tu();
#endif
		/* Enter Sleep */
        prevRptTick = tickNow;
#if ENABLE_METER_LOG
        tickNow = wise_wutmr_clk_to_ms(tickNow);
#endif
        /* Sleep until next report interval */
        sleepTick = nextRptTick - wise_wutmr_get_counter();
#if ENABLE_METER_LOG
        debug_print("sleepTick_ms=%d\n", wise_wutmr_clk_to_ms(sleepTick));
#endif
        my_io_set(DEMO_GPIO_PIN_1, 0);    /* SLEEP =================*/
        wise_system_sleep(wise_wutmr_clk_to_ms(sleepTick));
        //my_delay_ms(wise_wutmr_clk_to_ms(sleepTick));
        my_io_set(DEMO_GPIO_PIN_1, 1);    /* Wakeup =================*/
    }
}


/**+
 * @brief Periodic scheduler callback to request meter report TX.
 *
 * Sets @ref reportRequest for meter task to send a report frame.
 *
 * @param[in] pData Scheduler context pointer (unused).
 *
 * @note If the previous report has not been processed yet (reportRequest still set),
 *       it prints a "missed" message.
 */
static void _meter_report_timer(void *pData)
{
    (void)pData;

    if (reportRequest == 1) {
        debug_print("WMbus tx missed\n");
    }
    debug_print("WMbus tx trig\n");
    reportRequest = 1;
}

/**
 * @brief Setup meter demo: create meter task and periodic report scheduler.
 *
 * Creates a low-priority task running ::_meter_proc() and enables it.
 * Adds a periodic scheduler entry to trigger ::_meter_report_timer() every
 * @ref METER_REPORT_INTERVAL.
 */
static void _setup_wmbus_demo_meter(void)
{
    int meterTaskId = -1;

    reportRequest = 0;
    meterState = E_MTR_STAT_IDLE;

    meterTaskId = wise_create_task(_meter_proc, NULL, "mtrtsk", E_WISE_TASK_PRI_LOW);
    if (meterTaskId >= 0) {
        wise_set_task_active(meterTaskId);
    }

    wise_schlr_add_periodical(MS_TO_SCHLR_UNIT(METER_REPORT_INTERVAL), _meter_report_timer, NULL);
}

/* ======================= Collector related functions ======================= */

/**
 * @brief Build and transmit a collector response (null frame).
 *
 * Frame is built into @ref mbusTxBuffer by ::wmbus_setup_null_frame() and then
 * transmitted by ::wise_radio_wmbus_tx_frame().
 *
 * Side effects:
 * - Increments @ref accessNumber after sending
 */
void _collector_response(void)
{
    uint16_t frameLen = 0;

    memset(mbusTxBuffer, 0, WMBUS_TX_BUF_LEN);
    frameLen = wmbus_setup_null_frame(mbusTxBuffer, accessNumber, wmbusAccessbility, true, false);
    //frameLen = 12;
    //debug_print("frameLen=%d\n", frameLen);
    wise_radio_wmbus_tx_frame(WMBUS_RADIO_INTF, mbusTxBuffer, frameLen);

    accessNumber++;
}

/**
 * @brief Collector task procedure.
 *
 * Behavior:
 * - When @ref frameReceived is set:
 *   - If the received frame is valid:
 *     - Waits for a fixed ACK delay (@ref COLLECTOR_ACK_TIME) compensated by
 *       RX timestamp delta, then transmits response via ::_collector_response().
 *     - Dumps received meter report info via ::wmbus_dump_frame_info().
 *   - Clears flags/metadata and restarts one-shot RX.
 */
static void _collector_proc(void)
{
    if (frameReceived)
    {
        if (rxFrameMeta.valid)
        {
            uint32_t delayTick = 0;
            uint32_t logTime = wise_get_tu();
            uint32_t now = wise_tick_get_counter();

            delayTick = MS_TO_CLK(COLLECTOR_ACK_TIME) - (now - rxFrameMeta.timestamp);
            wise_tick_delay_us(CLK_TO_US(delayTick));

            _collector_response();

            wise_log_time_info(logTime);
            debug_print("received meter report rssi=%d\n", rxFrameMeta.rssi);
            //wmbus_dump_frame_info(mbusRxBuffer, rxFrameMeta.data_len);
        }

        frameReceived = 0;
        memset(&rxFrameMeta, 0, sizeof(rxFrameMeta));
        wise_radio_mbus_rx_start(WMBUS_RADIO_INTF, RADIO_RX_ONE_SHOT);
    }
}

/**
 * @brief Setup collector demo: create collector task and start one-shot RX.
 *
 * Creates a low-priority task running ::_collector_proc() and enables it.
 * Starts one-shot RX immediately.
 */
static void _setup_wmbus_demo_collector(void)
{
    int collectorTaskId = -1;

    collectorTaskId = wise_create_task(_collector_proc, NULL, "clttsk", E_WISE_TASK_PRI_LOW);
    if (collectorTaskId >= 0) {
        wise_set_task_active(collectorTaskId);
    }

    frameReceived = 0;
    wise_radio_mbus_rx_start(WMBUS_RADIO_INTF, RADIO_RX_ONE_SHOT);
}

/** @} */ /* end of WISE_EXAMPLE_APP_WMBUS */
