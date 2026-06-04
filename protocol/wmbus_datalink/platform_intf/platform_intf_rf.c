/*
 * Copyright (C) 2025 Elite Semiconductor Microelectronics Technology Inc
 * All rights reserved.
 *
 */

#include "platform_intf_rf.h"
#include "wise_gpio_api.h"
#include "wise_tick_api.h"
#include "wise_uart_api.h"


#include "api/wise_gptmr_api.h"
#include "radio_lib/wise_radio_api.h"
#include "api/wise_sys_api.h"
#include "core_event_def.h"

#include "wise_radio_wmbus_api.h"
#include "wmbus_datalink_dll.h"
#include "wmbus_datalink_fsm.h"

uint32_t timing_check[32];
uint8_t flag_timing_check = 1;

#define RADIO_BUFFER_LEN 2048

const int8_t defRadioIntf = 0;

uint8_t actChannel       = 20;
uint8_t radioInited      = 0;
uint8_t radioMode        = 0;
uint8_t radioConfigured  = 0;
uint8_t txPwrLevel       = 127;
uint32_t rxErrCount      = 0;
uint32_t rxGoodCount     = 0;
uint8_t rxStarted        = 0;
uint8_t rxLog            = 0;


uint8_t radioBufferPool[RADIO_BUFFER_LEN];
WISE_RADIO_BUFFER_T radioBuffer = {RADIO_BUFFER_LEN, (uint32_t)radioBufferPool};

#ifndef RADIO_MAX_FRAME_LEN // defined in preprocessor if necessary
//If enable encryption, it should be more than 32 bytes
#define RADIO_MAX_FRAME_LEN    64                 //256
#endif

static void radioEventCb(WISE_RADIO_EVT_T evt);

void platform_dtm_rf_init(uint8_t role, uint8_t mode){
	wise_radio_wmbus_init(defRadioIntf);
	wise_radio_set_evt_callback(defRadioIntf, radioEventCb);
	wise_radio_set_buffer(defRadioIntf, &radioBuffer);
	wise_radio_set_tx_io_mode(defRadioIntf, CORE_IO_NONBLOCKING);

    wise_wmbus_crypto_init();
    wise_wmbus_crypto_set_key(wmbus_link_get_encrypt_key());

    wise_radio_wmbus_set_mode(defRadioIntf, role, mode);      
	wise_radio_set_tx_pwr(defRadioIntf, 127);

    radioMode       = 0;
    radioConfigured = 1;
}

void platform_wmbus_rf_init(uint8_t role, uint8_t mode)
{
    if (!radioInited) {
        init_rand(wise_tick_get_counter());

        wise_radio_wmbus_init(defRadioIntf);
        wise_radio_set_evt_callback(defRadioIntf, radioEventCb);
        wise_radio_set_buffer(defRadioIntf, &radioBuffer);
        wise_radio_set_tx_io_mode(defRadioIntf, CORE_IO_NONBLOCKING);
        wise_wmbus_crypto_init();
        wise_wmbus_crypto_set_key(wmbus_link_get_encrypt_key());
		wise_radio_wmbus_set_mode(defRadioIntf, role, mode);
        wise_radio_set_tx_pwr(defRadioIntf, 127);

        radioInited = 1;
    }

    radioMode       = 0;
    radioConfigured = 1;

    rxGoodCount = 0;
    rxErrCount  = 0;
}


void platform_rf_deinit(void){
    //printf("platform_rf_deinit()\n");
    radioInited= 0;
    radioMode      = 0;
    radioConfigured= 0;

    wise_radio_deinit(defRadioIntf);

    wise_radio_wmbus_deinit(defRadioIntf);
}


uint32_t wmbus_bufAddr = 0; //javi

void radioEventCb(WISE_RADIO_EVT_T evt)
{
#if 0
	if (evt & WISE_RADIO_EVT_RX_FRAME) {
		WISE_RX_META_T meta;
		uint32_t bufAddr = 0;

		if (CORE_STATUS_SUCCESS == wise_radio_get_rx_frame_info(defRadioIntf, &bufAddr, &meta)) {
			rxGoodCount++;

			debug_print("Rx len=%d rssi=%d, Good/Err CNT = %ld/%ld\n", meta.dataLen, meta.rssi, rxGoodCount, rxErrCount);
		} 
		else
		{
			debug_print("rx read buffer fail\n");
        }
        
		wise_radio_release_rx_frame(defRadioIntf);
		
		if (rxLog == 1) {
			debug_print("timestamp=%ld\n", meta.timestamp);
			dump_buffer((unsigned char *)bufAddr, meta.dataLen);
		}
	}

	if (evt & WISE_RADIO_EVT_RX_ERR) {
		WISE_RX_META_T meta;
		uint32_t bufAddr = 0;
	
		if (CORE_STATUS_SUCCESS != wise_radio_get_rx_frame_info(defRadioIntf, &bufAddr, &meta)) {
			debug_print("rx read buffer fail\n");
		}

		rxErrCount++;
		wise_radio_release_rx_frame(defRadioIntf);
		debug_print("Good/Err CNT = %ld/%ld\n", rxGoodCount, rxErrCount);
		debug_print("E F\n");
		if (rxLog == 1) {
			debug_print("timestamp=%ld\n", meta.timestamp);
			dump_buffer((unsigned char *)bufAddr, meta.dataLen);
		}
	}
#else
	
    if (evt & WISE_RADIO_EVT_RX_SYNC_WORD) {
		wmbus_link_gpio_toggle(7);   //GW, Rx SYNC_WORD ISR
		wmbus_link_gpio_toggle(13);   //MTR, Rx SYNC_WORD ISR
		wise_event_post(CORE_EVT_MODULE_RADIO, WMBUS_RX_SYNC_WORD);
    }

    if ((evt & WISE_RADIO_EVT_RX_FRAME) || (evt & WISE_RADIO_EVT_RX_ERR)) {
        WISE_RX_META_T meta;
        //uint32_t bufAddr = 0;
        uint8_t validRx  = 0;

        if(flag_timing_check)
			timing_check[0] = wise_tick_get_counter()/40;

        if (WISE_SUCCESS ==
            wise_radio_get_rx_frame_info(defRadioIntf, &wmbus_bufAddr, &meta)) {
            if ((evt & WISE_RADIO_EVT_RX_FRAME) && meta.valid) {
                validRx = 1;
            } else {
                validRx = 0;
            }
        } else {
            debug_print("rx read buffer fail\n");
            validRx = 0;
        }

        wise_radio_release_rx_frame(defRadioIntf);

        if (validRx) {
			wmbus_link_gpio_toggle(2);   //GW, Rx ISR
			wmbus_link_gpio_toggle(8);   //MTR, Rx ISR

            if(wmbus_link_get_role() == WMBUS_GW){
            	/* support multi-connection with whitelist */
    	        wmbus_link_get_state_from_WL((uint8_t *)wmbus_bufAddr);
	        }
	        else{   //Meter role
	            if(wmbus_link_get_meter_only_accept_gw()){
	                if(wmbus_link_get_is_installed()){
	                    //check the source from GW or not
	                    if(wmbus_link_meter_check_packet_from_gw((uint8_t *)wmbus_bufAddr) == 0){
	                        //Should not print anything
    	                    //debug_print("@@\n");    //javi
	                        return;
	                    }
	                }
	            }
	        }
            //wmbus_fsm(WMBUS_RX_DONE);   //javi
            wise_event_post(CORE_EVT_MODULE_RADIO, WMBUS_RX_DONE);

            rxGoodCount++;
#ifdef WMBUS_DTM
           	//debug_print(".");
            debug_print("Rx len=%d rssi=%d, Good/Err CNT = %ld/%ld\n",
                        meta.data_len, meta.rssi, rxGoodCount, rxErrCount);
#endif
        } else {
			wmbus_link_gpio_toggle(7);   //GW, Rx Invalid
			wmbus_link_gpio_toggle(13);   //MTR, Rx Invalid
			
            wise_event_post(CORE_EVT_MODULE_RADIO, WMBUS_RX_ERROR);

            rxErrCount++;
            debug_print("Invalid rx, Good/Err CNT = %ld/%ld\n", rxGoodCount,
                        rxErrCount);
        }
#ifdef WMBUS_DTM
		wise_radio_mbus_rx_start(defRadioIntf, 0, RADIO_RX_ONE_SHOT);
#endif
        if (rxLog == 1) {
            debug_print("timestamp=%ld\n", meta.timestamp);
            dump_buffer((unsigned char *)wmbus_bufAddr, meta.data_len);
        }
    }
#endif

    /* handle Tx done event */
    if (evt & WISE_RADIO_EVT_TX_DONE) {
	if(flag_timing_check){
		timing_check[3] = wise_tick_get_counter()/40;
		flag_timing_check = 0;
	}
        wmbus_link_gpio_toggle(3);   //GW, Tx done
        wmbus_link_gpio_toggle(9);   //MTR, Tx done
        //wmbus_fsm(WMBUS_TX_DONE);   //javi
        wise_event_post(CORE_EVT_MODULE_RADIO, WMBUS_TX_DONE); //javi
    }
}

void platform_rf_start_rx(void)
{

    wise_radio_mbus_rx_start(defRadioIntf, RADIO_RX_ONE_SHOT);

#ifdef WMBUS_DTM
	rxGoodCount = 0;
	rxErrCount	= 0;
#endif
    rxStarted = 1;
}

void platform_rf_stop_rx(void)
{
    wise_radio_rx_stop(defRadioIntf);
    rxStarted = 0;
#ifdef WMBUS_DTM
	debug_print("Received %ld packets successfully.\n", rxGoodCount);
#endif
}

void platform_rf_tx_frame(uint8_t* pFrame, uint8_t length){
    //printf("%s()\n", __func__);//javi
	if(flag_timing_check)
		timing_check[1] = wise_tick_get_counter()/40;
		
wmbus_link_gpio_toggle(4);   //GW, process Tx actions
    wise_radio_wmbus_tx_frame(defRadioIntf, pFrame, length);   //javi
wmbus_link_gpio_toggle(4);   //GW, process Tx actions

	if(flag_timing_check)
		timing_check[2] = wise_tick_get_counter()/40;
}

void platform_rf_set_mode(uint8_t role, uint8_t mode){
    wise_radio_wmbus_set_mode(defRadioIntf, role, mode);
}

int8_t platform_rf_set_max_frame_len(uint16_t maxLen){
    return wise_radio_wmbus_set_max_frame_len(defRadioIntf, maxLen);
}

void platform_rf_set_txpwr(uint8_t _inputpwr)
{
    txPwrLevel = _inputpwr;
    wise_radio_set_tx_pwr(defRadioIntf, txPwrLevel);
}

uint8_t platform_rf_get_txpwr(void)
{
    return txPwrLevel;
}

uint8_t isRadioConfigured(void)
{
    return radioConfigured;
}

uint8_t isRxOn(void)
{
    return rxStarted;
}

uint32_t platform_rf_get_frequence(void)
{
    uint32_t freq = 0;
    wise_radio_get_channel_freq(defRadioIntf, actChannel, &freq);
    return freq;
}

uint8_t isInputPwrVaild(uint8_t _inputpwr)
{
    return (_inputpwr <= MAX_TX_PWR_LEVEL) ? 1 : 0;
}

void radioSetRxLog(uint8_t _val)
{
    rxLog = _val;
}

void wmbus_link_dump_timing_check(void){
    for (uint8_t i; i < 4; i++) {
        printf("i=%d, t=%d\n", i, timing_check[i]);
    }
	debug_print("1=%dus, 2=%dus, rx2tx=%dus\n", timing_check[1] - timing_check[0], timing_check[2] - timing_check[1], timing_check[3]-timing_check[0]);
	memset(timing_check, 0, sizeof(timing_check));
	flag_timing_check = 1;
}

