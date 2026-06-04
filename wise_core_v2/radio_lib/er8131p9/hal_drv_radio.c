/*
 * Copyright (C) 2025 Elite Semiconductor Microelectronics Technology Inc
 * All rights reserved.
 *
 */

#include "wise_core.h"
#include "hal_intf_radio.h"
#include "hal_intf_pmu.h"

#include "hal_drv_radio.h"

#include "drv/hal_drv_pmu.h"
#include "drv/hal_drv_sys.h"
#include "drv/hal_drv_dma.h"

#include "ana_er8130.h"
#include "bbp_er8130.h"
#include "mac_er8130.h"

#ifdef ES_DEVICE_TRX_RADIO
#include "xcvr04/peri/platform/common/trx_ctrl/hal_trx_ctrl.h"
#include "xcvr04/peri/platform/common/drv/hal_drv_trx_pmu.h"
#include "xcvr04/peri/platform/common/drv/hal_drv_trx_sys.h"

#include "xcvr04/ana_xcvr04.h"
#include "xcvr04/bbp_xcvr04.h"
#include "xcvr04/mac_xcvr04.h"

#include "xcvr04/host_intf/host_intf_api.h"
#endif

#include "util_debug_log.h"

/* Static function forward declarations */
static void _hal_drv_radio_set_phr_cfg(int8_t phy_idx, RADIO_CFG_T *radio_cfg);
static void _hal_drv_radio_set_crc_cfg(int8_t phy_idx, RADIO_CFG_T *radio_cfg, uint8_t cfg_target);
static void _hal_drv_radio_set_payload_order(int8_t phy_idx, RADIO_CFG_T *radio_cfg, uint8_t cfg_target);

//kevinyang, 20250427, moved from wise_core.h, should be moved to right place
/**
 * @enum align_clk_src
 * @brief Enum for alignment clock sources.
 *
 * This enumeration defines the possible clock sources for alignment.
 */
enum align_clk_src {
    ALIGN_CLK_SRC_40M = 0, /**< 40 MHz clock source. */
    ALIGN_CLK_SRC_TPM = 1, /**< TPM clock source. */
};

/**
 * @enum mcu_clk_factor
 * @brief Enum for MCU clock division factors.
 *
 * This enumeration defines the division factors for the MCU clock.
 */
enum mcu_clk_factor {
    CLK_DIV_1 = 0, /**< Divide by 1. */
    CLK_DIV_2,     /**< Divide by 2. */
    CLK_DIV_4,     /**< Divide by 4. */
    CLK_DIV_8,     /**< Divide by 8. */
};

static RADIO_ADAPT_T radio_adpt[RADIO_PHY_NUM] = {0};

static const TX_PWR_MAPPING TX_PWR_TABLE[] =
{
    //pwr_dbm   gain_val
    {-6,        2},
    {-2,        3},
    { 0,        4},
    { 2,        5},
    { 3,        6},
    { 4,        7},
    { 5,        8},
    { 6,        9},
    { 7,        10},
    { 8,        12},
    { 9,        15},
    { 10,       21},
    { 11,       27},
};

void *hal_drv_radio_get_adapt(int8_t phy_idx)
{
    return (void *)&radio_adpt[phy_idx];
}

void hal_drv_radio_set_adapt(int8_t phy_idx)
{
    radio_adpt[phy_idx].phy_idx = phy_idx;

    if (phy_idx == PHY_IDX_0) {
        radio_adpt[phy_idx].pa_type = hal_drv_sys_get_pa_type();
        radio_adpt[phy_idx].match_type = hal_drv_sys_get_board_match_type();
        radio_adpt[phy_idx].mac = mac_get_mac_info_er81xx();
        radio_adpt[phy_idx].bbp = bbp_get_bbp_info_er81xx();
        radio_adpt[phy_idx].ana = ana_get_ana_info_er81xx();

        hal_drv_pmu_set_dyn_gate(MODEM_DYN_GATED | ANCTL_DYN_GATED | FLCTL_DYN_GATED);
        hal_drv_pmu_set_clk_src_align(ALIGN_CLK_SRC_TPM);
        hal_drv_pmu_set_mcu_clk_factor(CLK_DIV_1);
    }

#ifdef ES_DEVICE_TRX_RADIO

    if (phy_idx == PHY_IDX_1) {
        radio_adpt[phy_idx].pa_type = hal_drv_trx_sys_get_pa_type();
        radio_adpt[phy_idx].match_type = hal_drv_trx_sys_get_board_match_type();
        radio_adpt[phy_idx].mac = TRX_GET_MAC_INFO();
        radio_adpt[phy_idx].bbp = TRX_GET_BBP_INFO();
        radio_adpt[phy_idx].ana = TRX_GET_ANA_INFO();
    }

#endif
}

#define MS_TO_CNT(m) (m*100000)
void hal_drv_radio_delay_ms(uint32_t ms)
{
    for (uint32_t i=0; i<ms; i++) {
        __asm volatile("nop");
    }
}

void hal_drv_radio_delay_10us(void)
{
    for (uint32_t i=0; i<15; i++) {
        __asm volatile("nop");
    }
}

typedef void (*mac_dispatch_fn_t)(void);
static mac_dispatch_fn_t s_mac_dispatch;

static RAM_TEXT void mac_isr_body(void)
{
    if (radio_adpt[PHY_IDX_0].isr_callback) {
        radio_adpt[PHY_IDX_0].isr_callback(radio_adpt[PHY_IDX_0].isr_cb_data);
    }
}

static void hal_drv_mac_init_dispatch(void)
{
    s_mac_dispatch = mac_isr_body;
}

void hal_drv_radio_set_isr_cb(int8_t phy_idx, HAL_ISR_CALLBACK cb_proc, void *cb_data)
{
    hal_drv_mac_init_dispatch();
    radio_adpt[phy_idx].isr_callback = cb_proc;
    radio_adpt[phy_idx].isr_cb_data  = cb_data;

#ifdef ES_DEVICE_TRX_RADIO
    if (phy_idx == PHY_IDX_1) {
        host_intf_register_radio_int_callback(cb_proc, cb_data);
    }
#endif
}

uint32_t hal_drv_radio_get_int_status(int8_t phy_idx)
{
    uint32_t status = mac_get_interrupt_status_er81xx();

    if(status & MAC_INT_RX_MASK) {
        radio_adpt[phy_idx].mac->radio_rx_info.rx_msr.rx_status.rx_ok++;
    }
    if(status & MAC_INT_RXERR_MASK) {
        radio_adpt[phy_idx].mac->radio_rx_info.rx_msr.rx_status.rx_err++;
    }
    
    return status;
}

void hal_drv_radio_clear_status(int8_t phy_idx, uint32_t status)
{
    mac_clear_interrupt_status_er81xx(status);
}

void hal_drv_radio_get_rx_info(int8_t phy_idx, void *rx_meta)
{
    MAC_INFO_T *mac_info = radio_adpt[phy_idx].mac;

    mac_get_rx_val_len_er81xx(&mac_info->radio_rx_info);
    bbp_get_rx_info_er81xx(&mac_info->radio_rx_info);
    ana_get_ch_freq_er81xx(&mac_info->radio_rx_info);

    memcpy(rx_meta, (void *) & (mac_info->radio_rx_info.rx_meta), sizeof(RADIO_FRAME_META_T));
}

void hal_drv_radio_set_pwr_mode(int8_t phy_idx, uint8_t mode)
{
    if (mode == PWR_MODE_SLEEP || mode == PWR_MODE_DEEP_SLEEP) {
        hal_drv_dma_modem_backup();
    }
    ana_set_pwr_mode_er81xx(mode);
}

void hal_drv_radio_set_tx_pwr(int8_t phy_idx, uint8_t lv)
{
    ana_set_tx_pwr_lv_er81xx(radio_adpt[phy_idx].radio_cfg.mod_type, lv);
}

const TX_PWR_MAPPING* hal_drv_radio_get_tx_pwr_table(uint8_t* levelNum)
{
    *levelNum = sizeof(TX_PWR_TABLE)/sizeof(TX_PWR_MAPPING);

    return TX_PWR_TABLE;
}

uint8_t hal_drv_radio_get_phy_mode(int8_t phy_idx)
{
    return radio_adpt[phy_idx].radio_cfg.phy_mode;
}

void hal_drv_radio_set_phy_mode(int8_t phy_idx, uint8_t phy_mode)
{
    radio_adpt[phy_idx].radio_cfg.phy_mode = phy_mode;
}

void hal_drv_radio_set_int_en_mask(int8_t phy_idx, uint32_t mask)
{
    radio_adpt[phy_idx].int_mask = mask;
}

uint32_t hal_drv_radio_get_int_en_mask(int8_t phy_idx)
{
    return radio_adpt[phy_idx].int_mask;
}

void hal_drv_radio_enable_interrupt(int8_t phy_idx)
{
    mac_enable_interrupt_er81xx(radio_adpt[phy_idx].int_mask);
}

void hal_drv_radio_disable_interrupt(int8_t phy_idx)
{
    mac_disable_interrupt_er81xx();
}

HAL_STATUS hal_drv_radio_wait_rssi_rdy(int8_t phy_idx)
{
    HAL_STATUS status = HAL_NO_ERR;
    //uint32_t to = 1000, to_cnt = 0;

    // 0 is ready, 1 is waitting
    //this resiger work, but timeing is wrong 
    //while (bbp_chk_rssi_rdy_er81xx() && (to_cnt++ < to)) {
    //    hal_drv_sys_tick_delay_us(1);
    //}

    //status = (to_cnt >= to) ? HAL_ERR : HAL_NO_ERR;

    //it need to delay 100ms for getting cca value correctly
    hal_drv_cpu_tick_delay_us(100000);

    return status;
}

uint8_t hal_drv_radio_rx_stop(int8_t phy_idx)
{
    return mac_rx_stop_er81xx(radio_adpt[phy_idx].radio_cfg.phy_mode);
}

void hal_drv_radio_print_rx_info(int8_t phy_idx)
{
    MAC_INFO_T *mac_info = radio_adpt[phy_idx].mac;

    if (mac_info->radio_rx_info.rx_msr.out_en) {
        WISE_LOG_DBG("XT> tm41 %ld %ld %d %04x %d %ld#\n",
               mac_info->radio_rx_info.rx_msr.rx_status.rx_ok,
               mac_info->radio_rx_info.rx_msr.rx_status.rx_err,
               mac_info->radio_rx_info.rx_msr.agc_idx,
               mac_info->radio_rx_info.rx_meta.rssi,
               mac_info->radio_rx_info.rx_msr.ib_pwr,
               mac_info->radio_rx_info.rx_msr.gfo_est);

        if (radio_adpt[phy_idx].radio_cfg.phy_mode == PHY_MODE_CCA) {
            hal_drv_cpu_tick_delay_us(50000);
        }
    }
}

void hal_drv_radio_set_ctrl_mode(int8_t phy_idx, uint8_t ctrl_mode)
{
    ana_set_ctrl_mode_er81xx(ctrl_mode);
}

void hal_drv_radio_rx_start(int8_t phy_idx, uint32_t rx_max_len)
{
    mac_set_rx_maxlen_er81xx(rx_max_len);
    // uint32_t dr = ana_get_data_rate_er81xx();
    mac_rx_start_er81xx(radio_adpt[phy_idx].radio_cfg.phy_mode);
    // hal_drv_radio_delay_10us();
    // bbp_set_ddc_if_phi_er81xx(radio_adpt[phy_idx].radio_cfg.phy_mode, dr);
}

void hal_drv_radio_set_rx_restart(int8_t phy_idx, uint8_t enable)
{
    mac_set_rx_restart_er81xx(enable);
}

uint8_t hal_drv_radio_get_rx_busy(int8_t phy_idx)
{
    return mac_get_rx_fsm_busy_er81xx();
}

void hal_drv_radio_enable_singletone(int8_t phy_idx, uint32_t pwr_lv, uint8_t enable)
{
    ana_enable_singletone_er81xx(radio_adpt[phy_idx].radio_cfg.mod_type, pwr_lv, enable);
}

void hal_drv_radio_enable_repeat_mode(uint32_t rpt_len, bool enable)
{
    ana_enable_repeat_mode_er81xx(rpt_len, enable);
}

void hal_drv_radio_set_ch(int8_t phy_idx, uint32_t ch)
{
    radio_adpt[phy_idx].radio_cfg.ch_freq = ch;

    ana_set_ch_freq_er81xx(ch);
}

void hal_drv_radio_set_data_rate(int8_t phy_idx, uint8_t phy_mode, uint32_t data_rate)
{
    radio_adpt[phy_idx].radio_cfg.data_rate = data_rate;

    /*=====set tx data rate =====*/
    mac_set_tx_data_rate_er81xx(data_rate);

    /*=====set rx data rate =====*/
    ana_set_rx_data_rate_er81xx(phy_mode, data_rate, radio_adpt[phy_idx].mod_idx, radio_adpt[phy_idx].radio_cfg.wmbus_mode);
}

void hal_drv_radio_set_freq_devia(int8_t phy_idx, uint32_t freq_devia)
{
    ana_set_freq_devia_er81xx(freq_devia);
}

void hal_drv_radio_set_osr(int8_t phy_idx, uint32_t mod_type, HAL_DATA_RATE_T dr_idx)
{
    uint8_t osr = mac_get_osr_er81xx(mod_type, dr_idx);

    radio_adpt[phy_idx].osr = osr;

    bbp_set_osr_er81xx(osr);

    /* Not supported */;

    if (phy_idx == PHY_IDX_0) {
        hal_drv_pmu_set_bbp_cic_clk(osr, dr_idx);

        if (radio_adpt[phy_idx].radio_cfg.phy_mode == PHY_MODE_MBUS) {
            hal_drv_pmu_set_bbp_mbus_cic_clk(dr_idx);
        }
    }

#ifdef ES_DEVICE_TRX_RADIO

    if (phy_idx == PHY_IDX_1) {
        hal_drv_trx_pmu_set_bbp_cic_clk(osr, dr_idx);
    }

#endif
}

void hal_drv_radio_tx_start(int8_t phy_idx, uint8_t *tx_buf, uint32_t tx_len)
{
    mac_tx_start_er81xx(tx_buf, tx_len);
}

void hal_drv_radio_tx_stop(int8_t phy_idx)
{
    mac_tx_stop_er81xx();
}

void _hal_drv_radio_set_mod_type(int8_t phy_idx, uint32_t mod_type)
{
    mac_set_mod_type_er81xx(mod_type);
    ana_set_mod_type_er81xx(mod_type);
}

void _hal_drv_radio_set_tx_init(int8_t phy_idx)
{
    uint32_t mod_type       = radio_adpt[phy_idx].radio_cfg.mod_type;
    uint32_t data_rate      = radio_adpt[phy_idx].radio_cfg.data_rate;
    uint8_t pa_type         = radio_adpt[phy_idx].pa_type;
    uint8_t mat_type        = radio_adpt[phy_idx].match_type;
    HAL_DATA_RATE_T dr_idx  = radio_adpt[phy_idx].dr_idx;
    uint8_t tx_pwr_lv       = radio_adpt[phy_idx].radio_cfg.tx_pwr_lv;

    /*=====ANA=====*/
    ana_set_pa_cfg_er81xx(pa_type, mat_type, mod_type, data_rate);
    ana_set_pa_pwr_tbl_er81xx(mod_type);
    ana_set_tx_pwr_lv_er81xx(mod_type, tx_pwr_lv);
    ana_set_tx_ramp_cfg_er81xx(mod_type);

    /*=====BBP=====*/
    bbp_set_tx_filt_er81xx(mod_type, dr_idx);
}

void _hal_drv_radio_set_tx_cfg(int8_t phy_idx, RADIO_CFG_T *radio_cfg)
{
    mac_set_tx_phy_format_cfg_er81xx(radio_cfg->mod_type, radio_cfg->frame_hw_opt);

    mac_set_tx_preamble_er81xx(radio_cfg->pream, radio_cfg->pream_len);

    mac_set_tx_sync_word_er81xx(radio_cfg->mod_type, radio_cfg->sync_word, radio_cfg->sync_word_len);

    if (radio_cfg->phy_mode == PHY_MODE_MBUS) {
        mac_set_tx_wmbus_sync_word_er81xx(radio_cfg->wmbus_mode, radio_cfg->data_rate);
    }

    mac_set_tx_whitening_er81xx(radio_cfg->mod_type, (radio_cfg->frame_hw_opt & FRAME_HW_WHITENING ? 1 : 0));

    /* Configure PHR and CRC for TX */
    _hal_drv_radio_set_phr_cfg(phy_idx, radio_cfg);
    _hal_drv_radio_set_crc_cfg(phy_idx, radio_cfg, CRC_CFG_TARGET_TX);
    /* Configure DMA TX bit/byte reverse */
    _hal_drv_radio_set_payload_order(phy_idx, radio_cfg, CRC_CFG_TARGET_TX);
}

void _hal_drv_radio_set_rx_init(int8_t phy_idx)
{
    //uint32_t mod_type       = radio_adpt[phy_idx].radio_cfg.mod_type;
    uint32_t data_rate      = radio_adpt[phy_idx].radio_cfg.data_rate;
    uint8_t mod_idx         = radio_adpt[phy_idx].mod_idx;
    uint8_t phy_mode        = radio_adpt[phy_idx].radio_cfg.phy_mode;
    uint8_t wmbus_mode      = radio_adpt[phy_idx].radio_cfg.wmbus_mode;

    /*=====ANA=====*/
    ana_set_rx_atop_cfg_er81xx();

    ana_set_gain_src_er81xx(ANA_GAIN_SRC_BBP);

    ana_set_rx_gain_er81xx();

    ana_set_rx_filt_er81xx(phy_mode, data_rate, mod_idx, wmbus_mode);

    /*=====BBP=====*/
    bbp_set_basic_cfg_er81xx();
    bbp_setup_er81xx(phy_mode, data_rate, mod_idx, wmbus_mode);
}

/**
 * @brief Configure DMA payload order (bit/byte reverse) based on frame hardware options
 *
 * @param phy_idx Physical index
 * @param radio_cfg Radio configuration structure
 * @param cfg_target Configuration target (CRC_CFG_TARGET_TX or CRC_CFG_TARGET_RX)
 */
static void _hal_drv_radio_set_payload_order(int8_t phy_idx, RADIO_CFG_T *radio_cfg, uint8_t cfg_target)
{
    uint8_t bit_reverse = 0;
    uint8_t byte_reverse = 0;

    /* Determine bit/byte reverse settings based on frame hardware options */
    if (radio_cfg->frame_hw_opt & FRAME_HW_CRC) {
        if (radio_cfg->frame_hw_opt & FRAME_HW_DMA_REVERSE) {
            bit_reverse = 1;
            byte_reverse = 1;
        }
    }

    /* Apply settings to TX or RX */
    if (cfg_target == CRC_CFG_TARGET_TX) {
        mac_set_tx_payload_order_er81xx(bit_reverse, byte_reverse);
    }
    else {  // CRC_CFG_TARGET_RX
        mac_set_rx_payload_order_er81xx(bit_reverse, byte_reverse);
    }
}

void _hal_drv_radio_set_rx_cfg(int8_t phy_idx, RADIO_CFG_T *radio_cfg)
{
    uint8_t phy_mode        = radio_cfg->phy_mode;
    uint8_t wmbus_mode      = radio_cfg->wmbus_mode;
    uint32_t dr             = radio_cfg->data_rate;

    mac_set_rx_802154_keepfmt_er81xx(ENABLE);

    mac_set_rx_maxlen_er81xx(radio_cfg->rx_max_len);

    mac_set_rx_manchester_er81xx((radio_cfg->frame_hw_opt & FRAME_HW_MANCH ? 1 : 0));

    bbp_set_rx_syncword_er81xx(radio_cfg->sync_word, radio_cfg->sync_word_len);

    bbp_set_rx_pn9_er81xx((radio_cfg->frame_hw_opt & FRAME_HW_WHITENING ? 1 : 0));

    bbp_set_rx_fec_er81xx((radio_cfg->frame_hw_opt & FRAME_HW_FEC ? 1 : 0));

    if(phy_mode == PHY_MODE_MBUS) {
        mac_set_rx_wmbus_fmt_config_er81xx(wmbus_mode, dr);
    } else {
        /* Configure PHR and CRC for RX */
        _hal_drv_radio_set_phr_cfg(phy_idx, radio_cfg);
        _hal_drv_radio_set_crc_cfg(phy_idx, radio_cfg, CRC_CFG_TARGET_RX);
        /* Configure DMA RX bit/byte reverse */
        _hal_drv_radio_set_payload_order(phy_idx, radio_cfg, CRC_CFG_TARGET_RX);
    }
}

uint32_t _iqk_val_cal_average(const int16_t *iqk_val_p, const int16_t *iqk_val_a, int idx)
{
    int64_t sum_p = 0;
    int64_t sum_a = 0;
    int16_t avg_p = 0;
    int16_t avg_a = 0;
    uint32_t i;
    uint32_t result;

    //sign value calculation
    for (i = 0; i < idx; i++) {
        sum_p += iqk_val_p[i];
        sum_a += iqk_val_a[i];
    }

    //avoid overflow
    avg_p = (int16_t)(sum_p / idx);
    avg_a = (int16_t)(sum_a / idx);

    result = ((uint32_t)avg_a << 16) | ((uint32_t)avg_p & 0xFFFF);

    return result;
}

void _do_iqk_auto_mode(int8_t phy_idx, uint8_t mat_type)
{
    // Auto IQK mode is not supported yet
#if 0
    HAL_STATUS status   = HAL_NO_ERR;
    uint8_t mode = IQK_MODE_AUTO;
    uint8_t iqk_do_times = 10;
    uint16_t timeout;
    uint8_t idx;
    uint32_t iqk_val_rst = 0;

    uint32_t iqk_ch_freq = mac_get_iqk_ch_er81xx(mat_type);
    int16_t iqk_val_p[iqk_do_times];
    int16_t iqk_val_a[iqk_do_times];

    WISE_LOG_DBG("wait for doing iqk [%d] times at ch freq : [%ld]MHz\n", iqk_do_times, iqk_ch_freq);

    for (idx = 0; idx < iqk_do_times; idx++) {
        // Get LO value based on radio configuration
        uint32_t lo = ana_get_lo_for_data_rate_er8130(radio_adpt[phy_idx].radio_cfg.phy_mode, radio_adpt[phy_idx].radio_cfg.data_rate, radio_adpt[phy_idx].radio_cfg.wmbus_mode);

        // Get ADC clock value based on radio configuration
        uint32_t adc_clk = ana_get_adc_clk_er8130(radio_adpt[phy_idx].radio_cfg.phy_mode, radio_adpt[phy_idx].radio_cfg.data_rate);

        // this channel is set for iqk only
        ana_set_ch_freq_er81xx(iqk_ch_freq);

        ana_set_iqk_cfg_er81xx(mode, iqk_ch_freq, lo);
        bbp_set_iqk_cfg_er81xx(radio_adpt[phy_idx].dr_idx, adc_clk, lo);

        mac_rx_start_er81xx(radio_adpt[phy_idx].radio_cfg.phy_mode);

        // wait 800ms for rx start after reset (it's need this time to calculate data)
        hal_drv_sys_tick_delay_us(800000);

        timeout = 5000;
        while (timeout--) {
            if (!(ana_get_rx_status_er81xx()&ST_RX_IQ)) {
                //IQK done
                break;
            }
            
            if (timeout == 0) {
                WISE_LOG_DBG("[iqk error!] get iqk status time out!!\n");
                status = HAL_ERR;
            }                
        }

        mac_rx_stop_er81xx(radio_adpt[phy_idx].radio_cfg.phy_mode);

        bbp_set_iqk_lmt_er81xx(radio_adpt[phy_idx].bbp);

        // clear iqk special setting
        ana_clean_iqk_cfg_er81xx(mode);
        bbp_clean_iqk_cfg_er81xx();

        // record iqk value
        iqk_val_rst = bbp_get_iqk_val_er81xx();
        //WISE_LOG_DBG("-------------->iqk_val_rst = 0x%08x\n", iqk_val_rst);

        iqk_val_p[idx] = (int16_t)(iqk_val_rst & 0xffff);
        iqk_val_a[idx] = (int16_t)((iqk_val_rst >> 16) & 0xffff);
        WISE_LOG_DBG(">>");
    }

    WISE_LOG_DBG("\n");

    iqk_val_rst = _iqk_val_cal_average(iqk_val_p, iqk_val_a, iqk_do_times);

    bbp_set_iqk_val_er81xx(iqk_val_rst);

    WISE_LOG_DBG("final iqk val = 0x%08lx\n", iqk_val_rst);

    if (status == HAL_NO_ERR) {
        WISE_LOG_DBG("<<do iqk success>>\n");
    } else {
        WISE_LOG_DBG("<<do iqk fail!>>\n");
    }
#endif
}

static inline bool _iqk_is_spp_power_valid(uint16_t spp_power)
{
    return spp_power < IQK_SPP_POWER_THRESHOLD;
}

static bool _iqk_read_and_parse_result(int8_t phy_idx,
                                       uint32_t *iq_cal_result,
                                       uint16_t *rx_iq_p,
                                       uint16_t *rx_iq_a)
{
    *iq_cal_result = bbp_get_iqk_val_er81xx();

    if (*iq_cal_result == IQK_RESULT_INVALID_VALUE) {
        return false;
    }

    *rx_iq_p = (*iq_cal_result & BBP_RX_IQ_P_MASK) >> BBP_RX_IQ_P_POS;
    *rx_iq_a = (*iq_cal_result & BBP_RX_IQ_A_MASK) >> BBP_RX_IQ_A_POS;

    return true;
}

static void _iqk_log_attempt(uint8_t attempt_num, uint16_t spp_power,
                             uint32_t iq_cal_result, uint16_t rx_iq_p,
                             uint16_t rx_iq_a, bool is_success)
{
#if 0
    if (is_success) {
        WISE_LOG_DBG("BBP IQ Cal - Attempt: %d, SPP Power: 0x%04X, rx_iq_p: 0x%04X, rx_iq_a: 0x%04X, iq_cal_result: 0x%08lX\n",
               attempt_num, spp_power, rx_iq_p, rx_iq_a, iq_cal_result);
    } else if (iq_cal_result == IQK_RESULT_INVALID_VALUE) {
        WISE_LOG_DBG("BBP IQ Cal - Attempt: %d, SPP Power: 0x%04X, but iq_cal_result is 0x0 (invalid)\n",
               attempt_num, spp_power);
    } else {
        WISE_LOG_DBG("BBP IQ Cal - Attempt: %d, SPP Power: 0x%04X (>= 0x100), iq_cal_result: 0x%08lX, retrying...\n",
               attempt_num, spp_power, iq_cal_result);
    }
#endif
}

static void _iqk_hw_init(int8_t phy_idx, uint32_t ch_freq, uint8_t mode,
                         uint32_t lo, uint32_t adc_clk)
{
    ana_set_ch_freq_er81xx(ch_freq);
    mac_rx_start_er81xx(radio_adpt[phy_idx].radio_cfg.phy_mode);
    ana_set_iqk_cfg_er81xx(mode, ch_freq, lo);
    bbp_set_iqk_cfg_er81xx(radio_adpt[phy_idx].dr_idx, adc_clk, lo);
}

static void _iqk_hw_cleanup(int8_t phy_idx, uint8_t mode)
{
    mac_rx_stop_er81xx(radio_adpt[phy_idx].radio_cfg.phy_mode);
    ana_clean_iqk_cfg_er81xx(mode);
    bbp_clean_iqk_cfg_er81xx();
}

void _do_iqk_manual_mode(int8_t phy_idx, uint32_t ch_freq)
{
    HAL_STATUS status   = HAL_NO_ERR;
    uint8_t mode = IQK_MODE_MANUAL;

    // Calculate LO and ADC clock based on current radio configuration
    uint32_t lo = ana_get_lo_for_data_rate_er8130(radio_adpt[phy_idx].radio_cfg.phy_mode, radio_adpt[phy_idx].radio_cfg.data_rate, radio_adpt[phy_idx].radio_cfg.wmbus_mode);

    uint32_t adc_clk = ana_get_adc_clk_er8130(radio_adpt[phy_idx].radio_cfg.phy_mode, radio_adpt[phy_idx].radio_cfg.data_rate);

    // Calibration attempt control
    uint8_t attempt_idx;
#if (WISE_LOG_LEVEL >= 1)
    uint16_t final_spp_power = 0;
#endif
    // Per-attempt measurement variables
    uint16_t current_spp_power = 0;
    uint32_t current_iq_result = 0;
    uint16_t iq_phase_param = 0;
    uint16_t iq_amplitude_param = 0;

    // Initialize hardware for IQK calibration
    _iqk_hw_init(phy_idx, ch_freq, mode, lo, adc_clk);

    // Retry loop for IQK calibration with SPP Power validation
    for (attempt_idx = 0; attempt_idx < IQK_MANUAL_MAX_RETRY_ATTEMPTS; attempt_idx++) {
        // Trigger calibration and wait for completion
        bbp_iqk_trigger_er81xx();
        hal_drv_cpu_tick_delay_us(IQK_MANUAL_CALIBRATION_DELAY_US);

        // Read SPP Power to validate RF coupling quality
        current_spp_power = bbp_get_iqk_spp_power_er81xx();
#if (WISE_LOG_LEVEL >= 1)
        final_spp_power = current_spp_power;
#endif
        // Check if SPP Power indicates poor calibration quality
        if (!_iqk_is_spp_power_valid(current_spp_power)) {
            // Log retry due to poor SPP Power
            current_iq_result = bbp_get_iqk_val_er81xx();
            _iqk_log_attempt(attempt_idx + 1, current_spp_power, current_iq_result, 0, 0, false);
            status = HAL_ERR;
            continue;  // Retry
       }

        // SPP Power is good - read and validate IQK result
        if (!_iqk_read_and_parse_result(phy_idx, &current_iq_result,
                                        &iq_phase_param, &iq_amplitude_param)) {
            // Hardware returned 0x0 - convergence failure
            _iqk_log_attempt(attempt_idx + 1, current_spp_power, IQK_RESULT_INVALID_VALUE, 0, 0, false);
            status = HAL_ERR;
            continue;  // Retry
        }

        // Both SPP Power and IQ result are valid - success!
        _iqk_log_attempt(attempt_idx + 1, current_spp_power, current_iq_result, iq_phase_param, iq_amplitude_param, true);
        status = HAL_NO_ERR;
        break;  // Exit on success
    }

    // Check if all attempts were exhausted
    if (attempt_idx >= IQK_MANUAL_MAX_RETRY_ATTEMPTS && status == HAL_ERR) {
        WISE_LOG_ERR("BBP IQ Cal - Failed after %d attempts, final SPP Power: 0x%04X\n",
               IQK_MANUAL_MAX_RETRY_ATTEMPTS, final_spp_power);
    }

    // Clean up hardware configuration
    _iqk_hw_cleanup(phy_idx, mode);

    // Report final status
    if (status == HAL_NO_ERR) {
        WISE_LOG_DBG("<<do iqk success>>\n");
    } else {
        WISE_LOG_ERR("<<do iqk fail!>>\n");
    }
}

void _radio_do_iqk(int8_t phy_idx, IQK_MODE mode, uint32_t ch_freq)
{
    // WISE_LOG_DBG("===== [start to do iqk (manual(0)/auto(1): %d)] =====\n", mode);

    if (mode == IQK_MODE_AUTO) {
        _do_iqk_auto_mode(phy_idx, ch_freq);
    }

    if (mode == IQK_MODE_MANUAL) {
        _do_iqk_manual_mode(phy_idx, ch_freq);
    }
}

void hal_drv_radio_do_iqk(int8_t phy_idx, uint32_t ch_freq)
{
    uint8_t phy0_do_iqk = TRUE;

    if (phy_idx == PHY_IDX_0) {
        if (phy0_do_iqk) {
            _radio_do_iqk(PHY_IDX_0, IQK_MODE_MANUAL, ch_freq);
        } else {
            //WISE_LOG_DBG("<<phy_idx: (%d) iqk is disabled>>\n", phy_idx);
        }
    }

#ifdef ES_DEVICE_TRX_RADIO
    uint8_t phy1_do_iqk = FALSE;

    if (phy_idx == PHY_IDX_1) {
        if (phy1_do_iqk) {
            _radio_do_iqk(PHY_IDX_1, IQK_MODE_AUTO, mat_type);
        } else {
            WISE_LOG_DBG("<<phy_idx: (%d) iqk is disabled>>\n", phy_idx);
        }
    }

#endif

}

void hal_drv_radio_trig_tpm_calib(int8_t phy_idx, RADIO_CFG_T *radio_cfg)
{
    uint8_t curr_tx_ramp_tpm = 0;

    if (radio_cfg->data_rate < DATA_RATE_100K) {
        //threr is no need to to tpm calibration under 100K data rate
        return;
    }
    
    //set tpm dmi 
    ana_set_tpm_dmi_er81xx(radio_cfg->phy_mode, radio_cfg->mod_type, radio_cfg->data_rate);

    //set tpm cal
    ana_set_tpm_cal_er81xx(radio_cfg->mod_type, radio_cfg->data_rate);

    //trigger tx for enabling tpm cal onece

    hal_drv_radio_set_tx_pwr(phy_idx, 0);
    
    hal_drv_radio_set_ch(phy_idx, radio_cfg->ch_freq);

    curr_tx_ramp_tpm = hal_drv_radio_get_tx_ramp_tpm();
    if(curr_tx_ramp_tpm) {
        hal_drv_radio_set_tx_ramp_tpm(DISABLE);
    }

    ana_toggle_tx_en_er81xx();

    if(curr_tx_ramp_tpm) {
        hal_drv_radio_set_tx_ramp_tpm(ENABLE);
    }
}

void hal_drv_radio_get_tpm_cal_val(TPM_CAL_PARA *tpm_cal_val)
{
    tpm_cal_val->tpm_din_hb = ana_get_tpm_din_hb_er81xx();
    tpm_cal_val->kvc = ana_get_kvc_er81xx();
}

void hal_drv_radio_set_tpm_cal_val(TPM_CAL_PARA *tpm_cal_val)
{
    ana_set_tpm_din_hb_er81xx(tpm_cal_val->tpm_din_hb);
    ana_set_kvc_er81xx(tpm_cal_val->kvc);
}

uint8_t _hal_drv_radio_get_data_rate_idx(uint32_t data_rate)
{
    uint8_t dr_idx = 0;

    switch (data_rate) {
    case DATA_RATE_2M:
        dr_idx = E_HAL_DR_2M;
        break;

    case DATA_RATE_1M:
        dr_idx = E_HAL_DR_1M;
        break;

    case DATA_RATE_500K:
        dr_idx = E_HAL_DR_500K;
        break;

    case DATA_RATE_250K:
        dr_idx = E_HAL_DR_250K;
        break;

    case DATA_RATE_200K:
        dr_idx = E_HAL_DR_200K;
        break;

    case DATA_RATE_125K:
        dr_idx = E_HAL_DR_125K;
        break;

    case DATA_RATE_100K:
        dr_idx = E_HAL_DR_100K;
        break;

    case DATA_RATE_50K:
        dr_idx = E_HAL_DR_50K;
        break;

    case DATA_RATE_32P768K:
        dr_idx = E_HAL_DR_32P768K;
        break;

    case DATA_RATE_12P5K:
        dr_idx = E_HAL_DR_12P5K;
        break;
    
    case DATA_RATE_4P8K:
        dr_idx = E_HAL_DR_4P8K;
        break;        
    default:
        WISE_LOG_ERR("unknown data rate %d\n", (int)data_rate);
        dr_idx = E_HAL_DR_500K;
        break;
    }

    return dr_idx;
}

uint8_t _hal_drv_radio_get_mod_idx(int32_t data_rate, int32_t freq_devia)
{
   int32_t numer = 2 * freq_devia * 100;
   int32_t rounded = (numer + data_rate/2) / data_rate; // e.g. 25 = 0.25
   uint8_t mod_idx; 
   
   switch(rounded) {
    case 50:
        mod_idx = MOD_IDX_0P5;
        // WISE_LOG_DBG("mod_idx = 0.5\n");
        break;
    case 100:
        mod_idx = MOD_IDX_1;
        // WISE_LOG_DBG("mod_idx = 1\n");
        break;
    case 200:
        mod_idx = MOD_IDX_2;
        // WISE_LOG_DBG("mod_idx = 2\n");
        break;
    case 400:
        mod_idx = MOD_IDX_4;
        // WISE_LOG_DBG("mod_idx = 4\n");
        break;
    default:
        mod_idx = MOD_IDX_0P5;
        //WISE_LOG_DBG("mod_idx is bad = %ld(need to divided by 100) (set default to 0.5)\n", rounded);
        break;
   }
   
   return mod_idx;
}

void _hal_drv_radio_set_special_cfg(int8_t phy_idx, RADIO_CFG_T *radio_cfg)
{
    /*=====for user special config=====*/
    ana_set_user_cfg_er81xx();
    bbp_set_user_cfg_er81xx();
}

/**
 * @brief Configure PHR (Packet Header) hardware processing
 * @param phy_idx Physical layer index
 * @param radio_cfg Radio configuration structure containing PHR settings
 */
static void _hal_drv_radio_set_phr_cfg(int8_t phy_idx, RADIO_CFG_T *radio_cfg)
{
    /*===== phr config =====*/
    if (radio_cfg->frame_hw_opt & FRAME_HW_PHR) {
        if (radio_cfg->phy_mode == PHY_MODE_TRANSPARENT) {
            mac_enable_phr_check_er81xx(ENABLE);
        }
        mac_set_rx_phr_config_er81xx(radio_cfg->hdr_bytes, radio_cfg->length_bit_offset, ((radio_cfg->hdr_config & PHR_CFG_BIT_ENDIAN_MSB_FIRST) && (radio_cfg->hdr_bytes > 1)) ? 1 : 0, radio_cfg->length_bit_size);
        mac_set_rx_phr_exclude_crc_er81xx((radio_cfg->hdr_config & PHR_CFG_LENGTH_INCLUDE_CRC) ? 0 : 1);
        mac_set_tx_phr_config_er81xx(radio_cfg->hdr_bytes, radio_cfg->length_bit_offset, ((radio_cfg->hdr_config & PHR_CFG_BIT_ENDIAN_MSB_FIRST) && (radio_cfg->hdr_bytes > 1)) ? 1 : 0);

    }
    else {
        /* PHR hardware processing disabled - reset to defaults */
        if (radio_cfg->phy_mode == PHY_MODE_TRANSPARENT) {
            /* Disable CRC and PHR checks in transparent mode */
            mac_enable_crc_check_er81xx(DISABLE);
            mac_enable_phr_check_er81xx(DISABLE);
        }
        /* Reset RX PHR configuration */
        mac_set_rx_phr_config_er81xx(0, 0, 0, 0);
        mac_set_rx_phr_exclude_crc_er81xx(0);
        /* Reset TX PHR configuration */
        mac_set_tx_phr_config_er81xx(0, 0, 0);
    }
}

/**
 * @brief Calculate CRC bit endian configuration based on hardware specification
 * @param crc_config CRC configuration flags from RADIO_CFG_T
 * @param cfg_target Configuration target (TX or RX)
 * @param[out] crc_in Calculated input endianness (0=MSB first, 1=LSB first)
 * @param[out] crc_out Calculated output endianness (0=MSB first, 1=LSB first)
 *
 * @note Hardware specification requires different CRC_OUT logic for TX/RX:
 *       - TX mode: crc_out = !OUT_MSB
 *       - RX mode: crc_out = OUT_MSB
 *       CRC_IN is independent of TX/RX mode and only depends on INPUT_MSB_FIRST flag
 */
static void _hal_drv_radio_calc_crc_endian(uint8_t crc_config,
                                           uint8_t cfg_target,
                                           uint8_t *crc_in,
                                           uint8_t *crc_out)
{
    /* CRC_IN: Only determined by CRC_CFG_INPUT_MSB_FIRST
     * L (LSB first) → crc_in=1, M (MSB first) → crc_in=0 */
    *crc_in = (crc_config & CRC_CFG_INPUT_MSB_FIRST) ? 1 : 0;

    /* CRC_OUT: Determined by CRC_CFG_OUTPUT_MSB_FIRST and TX/RX mode
     * Independent of FRAME_HW_DMA_REVERSE and CRC_CFG_INPUT_MSB_FIRST!
     * TX mode: crc_out = !OUT_MSB
     * RX mode: crc_out = OUT_MSB */
    const uint8_t out_msb = (crc_config & CRC_CFG_OUTPUT_MSB_FIRST) ? 0 : 1;
    const uint8_t is_rx = (cfg_target == CRC_CFG_TARGET_RX) ? 1 : 0;
    *crc_out = is_rx ? out_msb : (1 - out_msb);
}

/**
 * @brief Reset CRC hardware to default values when CRC processing is disabled
 * @param phy_idx Physical layer index
 */
static void _hal_drv_radio_reset_crc_to_defaults(int8_t phy_idx)
{
    /* Default: LSB first for bit endian (din=1, dout=1 → HW reg=0) */
    mac_set_crc_bit_endian_er81xx(CRC_DEFAULT_BIT_ENDIAN_IN, CRC_DEFAULT_BIT_ENDIAN_OUT);

    /* Default: LSB first for byte endian */
    mac_set_crc_byte_endian_er81xx(CRC_DEFAULT_BYTE_ENDIAN);

    /* Disable CRC inversion */
    mac_set_crc_inverse_er81xx(CRC_DEFAULT_INVERSE);

    /* Reset CRC config: width=16, polynomial=0x1021 (CCITT), seed=0 */
    mac_set_crc_config_er81xx(CRC_DEFAULT_WIDTH, CRC_DEFAULT_POLYNOMIAL, CRC_DEFAULT_SEED);

    /* Disable PHR inclusion in CRC */
    mac_set_crc_include_phr_er81xx(CRC_DEFAULT_INCLUDE_PHR);

    /* Disable FCS endian inversion */
    mac_set_crc_endian_in_fcs_er81xx(CRC_DEFAULT_ENDIAN_IN_FCS);
}

/**
 * @brief Configure RX-specific CRC settings (Designer-recommended defaults)
 * @param phy_idx Physical layer index
 *
 * @note These settings are hardware designer's recommendations to ensure proper CRC validation:
 *       - CRC_ALTCHK: Enable alternative CRC check mode to isolate payload from CRC calculation
 *       - CRC_ENDIAN_IN_FCS: Set FCS endianness to ensure CRC field itself is excluded from computation
 *       This prevents the CRC field from being included in its own calculation.
 */
static inline void _hal_drv_radio_set_rx_crc_defaults(int8_t phy_idx)
{
    mac_set_crc_altchk_er81xx(CRC_RX_ALTCHK_DEFAULT);
    mac_set_crc_endian_in_fcs_er81xx(CRC_RX_ENDIAN_IN_FCS_DEFAULT);
}

/**
 * @brief Configure CRC hardware processing based on RADIO_CFG_T settings
 * @param phy_idx Physical layer index
 * @param radio_cfg Radio configuration structure containing CRC settings
 * @param cfg_target Configuration target (CRC_CFG_TARGET_TX or CRC_CFG_TARGET_RX)
 */
static void _hal_drv_radio_set_crc_cfg(int8_t phy_idx, RADIO_CFG_T *radio_cfg, uint8_t cfg_target)
{
    /*===== crc config =====*/
    if (radio_cfg->frame_hw_opt & FRAME_HW_CRC) {
        if (radio_cfg->phy_mode == PHY_MODE_TRANSPARENT) {
            mac_enable_crc_check_er81xx(ENABLE);
        }

        /* Calculate CRC bit endian configuration based on hardware specification */
        uint8_t crc_in = 0, crc_out = 0;
        _hal_drv_radio_calc_crc_endian(radio_cfg->crc_config, cfg_target, &crc_in, &crc_out);
        mac_set_crc_bit_endian_er81xx(crc_in, crc_out);

        /* Note: MAC_SET_CRC_BYTE_ENDIAN is currently not configured here.
         * Byte endian order is controlled by FRAME_HW_DMA_REVERSE flag
         * via MAC_SET_TX/RX_PAYLOAD_ORDER in set_tx/rx_cfg functions.
         * Direct byte endian setting may conflict with DMA reverse configuration.
         * TODO: Evaluate if CRC_BYTE_ENDIAN needs independent control or can be permanently removed.
         */

        /* Configure CRC parameters */
        mac_set_crc_inverse_er81xx((radio_cfg->crc_config & CRC_CFG_INVERT) ? 1 : 0);
        mac_set_crc_config_er81xx(radio_cfg->crc_width, radio_cfg->crc_polynomial, radio_cfg->crc_seed);
        mac_set_crc_include_phr_er81xx((radio_cfg->crc_config & CRC_CFG_INCLUDE_HEADER) ? 1 : 0);

        /* Apply RX-specific settings */
        if (cfg_target == CRC_CFG_TARGET_RX) {
            _hal_drv_radio_set_rx_crc_defaults(phy_idx);
        }
    }
    else {
        /* CRC hardware processing disabled - reset to defaults */
        _hal_drv_radio_reset_crc_to_defaults(phy_idx);
    }
}

HAL_STATUS hal_drv_radio_set_phy(int8_t phy_idx, RADIO_CFG_T *radio_cfg)
{
    HAL_STATUS status = HAL_NO_ERR;

    radio_adpt[phy_idx].mod_idx = _hal_drv_radio_get_mod_idx((int32_t)radio_cfg->data_rate, (int32_t)radio_cfg->freq_devia);
    radio_adpt[phy_idx].dr_idx = _hal_drv_radio_get_data_rate_idx(radio_cfg->data_rate);

    /*===== set basic config ===== */
    _hal_drv_radio_set_mod_type(phy_idx, radio_cfg->mod_type);
    hal_drv_radio_set_data_rate(phy_idx, radio_cfg->phy_mode, radio_cfg->data_rate);
    hal_drv_radio_set_freq_devia(phy_idx, radio_cfg->freq_devia);

    ana_set_basic_cfg_er81xx();
//  bbp_set_basic_cfg_er81xx();

    /*===== general setting ===== */
    ana_set_ctrl_mode_er81xx(CTRL_MODE_AUTO);

    ana_set_adc_cfg_er81xx(radio_cfg->phy_mode, radio_cfg->data_rate);

    ana_set_dcdc_cfg_er81xx(radio_adpt[phy_idx].pa_type, radio_adpt[phy_idx].match_type);

    ana_set_xtal_cfg_er81xx();

    ana_set_module_pd_rst_er81xx();

    ana_set_charge_pump_er81xx(radio_cfg->phy_mode, radio_cfg->data_rate);

    ana_set_iqbuf_ictrl_er81xx();

    ana_set_ldo_sel_er81xx(radio_adpt[phy_idx].pa_type);

    _hal_drv_radio_set_phr_cfg(phy_idx, radio_cfg);

    _hal_drv_radio_set_crc_cfg(phy_idx, radio_cfg, CRC_CFG_TARGET_TX);

    /*=====tx=====*/
    _hal_drv_radio_set_tx_init(phy_idx);
    _hal_drv_radio_set_tx_cfg(phy_idx, radio_cfg);

    /*=====rx=====*/
    hal_drv_radio_set_bbp_rate(phy_idx, 
                               radio_cfg->phy_mode,
                               radio_cfg->mod_type, 
                               radio_cfg->data_rate, 
                               radio_adpt[phy_idx].mod_idx);
    _hal_drv_radio_set_rx_init(phy_idx);
    _hal_drv_radio_set_rx_cfg(phy_idx, radio_cfg);

    /*===== for special case =====*/
    _hal_drv_radio_set_special_cfg(phy_idx, radio_cfg);

    /*=====do iqk=====*/
    // hal_drv_radio_do_iqk(phy_idx, radio_adpt[phy_idx].match_type);

#if 0 //kevinyang, 20250818, controled by intf layer
    /*=====enable interrupt=====*/
    radio_adpt[phy_idx].int_mask = (MAC_INT_EN_RX_MASK | 
                                    MAC_INT_EN_RXERR_MASK | 
                                    MAC_INT_EN_SYNCW_MASK |
                                    MAC_INT_EN_TX_MASK | 
                                    MAC_INT_EN_TXERR_MASK); //default
    mac_enable_interrupt_er81xx(radio_adpt[phy_idx].int_mask);
#endif

    return status;
}

void hal_drv_radio_set_panid(int8_t phy_idx, uint16_t pan_id)
{
    mac_set_panid_er81xx(pan_id);
}

void hal_drv_radio_set_short_addr(int8_t phy_idx, uint16_t s_addr)
{
    mac_set_short_addr_er81xx(s_addr);
}

void hal_drv_radio_set_long_addr(int8_t phy_idx, const uint8_t *l_addr)
{
    mac_set_long_addr_er81xx(l_addr);
}

typedef struct {
    uint8_t base;
    uint8_t multp;
} rx_to_cfg_t;

rx_to_cfg_t _calc_rx_to_cfg(uint32_t ms)
{
    uint32_t base_options[] = {200, 400, 1000, 20000}; // units: us
    uint8_t max_multp = 64;

    uint32_t target_us = ms * 1000;
    uint32_t best_diff = 0xFFFFFFFF;
    rx_to_cfg_t best_config = {0, 0};

    for (size_t i = 0; i < sizeof(base_options)/sizeof(base_options[0]); ++i) {
        uint32_t base = base_options[i];
        uint32_t est_mul = target_us / base;
        if (est_mul == 0) {
            est_mul = 1;
        }
        if (est_mul > max_multp) {
            est_mul = max_multp;
        }

        for (int delta = -1; delta <= 1; ++delta) {
            uint8_t mul = est_mul + delta;
            if (mul < 1 || mul > max_multp) {
                continue;
            }

            uint32_t total = base * mul;
            uint32_t diff = (total > target_us) ? (total - target_us) : (target_us - total);

            if (diff < best_diff) {
                best_diff = diff;
                best_config.base = i;
                best_config.multp = mul;

                if (diff == 0) {
                    return best_config;
                }
            }
        }
    }
    return best_config;
}

void hal_drv_radio_enable_rx_timeout(int8_t phy_idx, uint32_t rx_to_ms)
{
    rx_to_cfg_t cfg = _calc_rx_to_cfg(rx_to_ms);
//    WISE_LOG_DBG("rxto: base=%d, multp=%d\n", cfg.base, cfg.multp - 1);
    mac_enable_rx_timeout_er81xx(cfg.base, cfg.multp - 1);
}

void hal_drv_radio_disable_rx_timeout(int8_t phy_idx)
{
    mac_disable_rx_timeout_er81xx();
}

void hal_drv_radio_set_bbp_rate(int8_t phy_idx, uint8_t phy_mode, uint8_t mod_type, uint32_t data_rate, uint8_t mod_idx)
{
    // bbp_set_bt_rate_er81xx(phy_mode, mod_type, data_rate, mod_idx);
    hal_drv_pmu_set_bbp_rate(phy_mode, mod_type, data_rate, mod_idx);
}

#ifdef ES_DEVICE_TRX_RADIO
void hal_drv_radio_get_rx_fifo(uint8_t *rx_buf, uint32_t rx_len)
{
    hal_trx_read_rx_fifo((uint32_t *)rx_buf, rx_len);
}

void hal_drv_radio_reset_rx_fifo(void)
{
    hal_trx_reset_rx_fifo();
}
#endif

void hal_drv_radio_set_ed_thres(uint16_t thres)
{
    bbp_set_ed_threshold_er81xx(thres);
}

static uint8_t _agc_idx_auto_adjust(int8_t phy_idx, uint8_t init_idx)
{
    uint8_t idx = init_idx;

    bbp_set_agc_mode_er81xx(AGC_DEBUG_MODE, idx);
    hal_drv_cpu_tick_delay_us(AGC_SETTLE_DELAY_US);

    for (uint8_t i = 0; i < AGC_AUTO_ADJUST_MAX_ITERATIONS; i++) {
        uint16_t raw_pwr = bbp_get_inband_pwr_er81xx();

#if 0
        // translate dBm for display only
        int16_t pwr_dbm;
        if (raw_pwr >= AGC_PWR_RAW_POSITIVE_THRESHOLD) {
            pwr_dbm = -((int16_t)((0x400 - raw_pwr) >> 3));  // negative value
        } else {
            pwr_dbm = (int16_t)(raw_pwr >> 3);
        }

        WISE_LOG_DBG("[AGC] Iter %d: idx=%d, pwr=%ddBm (0x%03X)\n", i, idx, pwr_dbm, raw_pwr);
#endif
        // Check if power is within target range
        if (raw_pwr >= AGC_TARGET_PWR_MIN_RAW && raw_pwr <= AGC_TARGET_PWR_MAX_RAW) {
            break;  // Target achieved
        }

        // Determine if adjustment is needed and in which direction
        uint8_t need_adjustment = 0;

        if (raw_pwr < AGC_PWR_RAW_POSITIVE_THRESHOLD || raw_pwr > AGC_TARGET_PWR_MAX_RAW) {
            // Power too high: reduce gain index
            if (idx > 0) {
                idx--;
                need_adjustment = 1;
            }
        } else if (raw_pwr < AGC_TARGET_PWR_MIN_RAW) {
            // Power too low: increase gain index
            if (idx < AGC_MAX_INDEX) {
                idx++;
                need_adjustment = 1;
            }
        }

        if (need_adjustment) {
            bbp_set_agc_mode_er81xx(AGC_DEBUG_MODE, idx);
            hal_drv_cpu_tick_delay_us(AGC_SETTLE_DELAY_US);
        }
    }

    return idx;
}

uint16_t hal_drv_radio_rx_calib(int8_t phy_idx, uint8_t phy_mode, uint8_t times)
{
    int32_t sum = 0;
    uint16_t avg_raw = 0;
    int16_t ed_thres = 0x7FFF;
    uint8_t idx = bbp_get_agc_idx_er81xx();
    uint8_t thres_level = (phy_mode == PHY_MODE_MBUS) ? AGC_MBUS_ED_THRES_LEVEL : AGC_NORM_ED_THRES_LEVEL;
    

    if (times == 0) {
        goto no_calib;
    }
    
    // find the adjusted AGC index
    idx = _agc_idx_auto_adjust(phy_idx, idx);

    bbp_set_agc_mode_er81xx(AGC_DEBUG_MODE, idx);
    hal_drv_cpu_tick_delay_us(AGC_SETTLE_DELAY_US);
    for (uint32_t i = 0; i < times; ++i) {
        sum += bbp_get_inband_pwr_er81xx();
        hal_drv_cpu_tick_delay_us(AGC_SETTLE_DELAY_US);
        // WISE_LOG_DBG("[%s] IBPWR: %d\n", __func__, -((int16_t)((0x400 - bbp_get_inband_pwr_er81xx()) >> 3)));
    }

    avg_raw = (uint16_t)(sum / times);

    // translate to dBm
    int16_t avg_dbm;
    if (avg_raw >= AGC_PWR_RAW_POSITIVE_THRESHOLD) {
        avg_dbm = -((int16_t)((0x400 - avg_raw) >> 3));  // negative value
    } else {
        avg_dbm = (int16_t)(avg_raw >> 3);
    }
    ed_thres = avg_dbm + thres_level;

    bbp_set_ed_threshold_er81xx(ed_thres);
    bbp_set_agc_mode_er81xx(AGC_NORMAL_MODE, idx);

no_calib:
    // set the adjusted AGC index to the register
    bbp_set_agc_idx_er81xx(idx);
    return (uint16_t)ed_thres;
}

void hal_drv_radio_enable_cdr_est(uint8_t enable)
{
    bbp_enable_cdr_est_er81xx(enable);
}

void hal_drv_radio_set_dcdc_default_val(void)
{
    ana_set_dcdc_default_val_er81xx();
}

void hal_drv_radio_set_rx_data_rate(int8_t phy_idx, uint8_t phy_mode, uint32_t data_rate)
{
    ana_set_rx_data_rate_er81xx(phy_mode, data_rate, radio_adpt[phy_idx].mod_idx, radio_adpt[phy_idx].radio_cfg.wmbus_mode);
}

HAL_STATUS hal_drv_radio_set_rx_config(int8_t phy_idx, RADIO_CFG_T *radio_cfg)
{
    HAL_STATUS status = HAL_NO_ERR;

    radio_adpt[phy_idx].mod_idx = _hal_drv_radio_get_mod_idx((int32_t)radio_cfg->data_rate, (int32_t)radio_cfg->freq_devia);

    ana_set_adc_cfg_er81xx(radio_cfg->phy_mode, radio_cfg->data_rate);

    _hal_drv_radio_set_rx_cfg(phy_idx, radio_cfg);

    // No need to reconfigure baseband in non-wmbus mode
    if (radio_adpt[phy_idx].radio_cfg.phy_mode == PHY_MODE_MBUS) {
        bbp_setup_er81xx(radio_adpt[phy_idx].radio_cfg.phy_mode, radio_adpt[phy_idx].radio_cfg.data_rate, radio_adpt[phy_idx].mod_idx, radio_adpt[phy_idx].radio_cfg.wmbus_mode);
    }
              
    hal_drv_radio_set_data_rate(phy_idx, radio_cfg->phy_mode, radio_cfg->data_rate);

    hal_drv_radio_set_bbp_rate(phy_idx,
                              radio_adpt[phy_idx].radio_cfg.phy_mode, 
                              radio_adpt[phy_idx].radio_cfg.mod_type, 
                              radio_adpt[phy_idx].radio_cfg.data_rate, 
                              radio_adpt[phy_idx].mod_idx);

    _hal_drv_radio_set_special_cfg(phy_idx, radio_cfg);

    return status;
}

HAL_STATUS hal_drv_radio_set_tx_config(int8_t phy_idx, RADIO_CFG_T *radio_cfg)
{
    HAL_STATUS status = HAL_NO_ERR;

    radio_adpt[phy_idx].mod_idx = _hal_drv_radio_get_mod_idx((int32_t)radio_cfg->data_rate, (int32_t)radio_cfg->freq_devia);

    hal_drv_radio_set_data_rate(phy_idx, radio_cfg->phy_mode, radio_cfg->data_rate);
    hal_drv_radio_set_freq_devia(phy_idx, radio_cfg->freq_devia);
    _hal_drv_radio_set_tx_cfg(phy_idx, radio_cfg);

    return status;
}

void hal_drv_radio_set_ulpldo(uint8_t enable)
{
    ana_set_ulpldo_er81xx(enable);
}

void hal_drv_radio_set_ulpldo_enmode(uint8_t enable)
{
    ana_set_ulpldo_enmode_er81xx(enable);
}

uint8_t hal_drv_radio_get_tx_ramp_tpm(void)
{
    return ana_get_tx_ramp_tpm_er81xx();
}

void hal_drv_radio_set_tx_ramp_tpm(uint8_t enable)
{
    ana_set_tx_ramp_tpm_er81xx(enable);
}

void hal_drv_radio_enable_bod(uint8_t enable, uint8_t bod_lv)
{
    ana_set_bod_lv_er81xx(enable, bod_lv);
}

/* ANCTL_ST_REG (ANA_ANCTL_ST_REG_ADDR) field layout used for idle check:
 *   bits [4:0]  : TX FSM state  (0x0 = idle, 0x1 = init, both treated as idle)
 *   bits [8:5]  : RX FSM state  (0x0 = idle)
 */
#define MAC_STATUS_TX_STATE_POS   0
#define MAC_STATUS_TX_STATE_MASK  (0x1Fu << MAC_STATUS_TX_STATE_POS)
#define MAC_STATUS_RX_STATE_POS   5
#define MAC_STATUS_RX_STATE_MASK  (0x0Fu << MAC_STATUS_RX_STATE_POS)

#define MAC_TX_STATE_IDLE         0x0  /* TX fully idle          */
#define MAC_TX_STATE_INIT         0x1  /* TX init, treated as idle */
#define MAC_RX_STATE_IDLE         0x0  /* RX idle                */

uint8_t hal_drv_radio_is_state_idle(void)
{
    uint32_t reg     = ana_get_mac_status_er81xx();
    uint8_t tx_state = (reg & MAC_STATUS_TX_STATE_MASK) >> MAC_STATUS_TX_STATE_POS;
    uint8_t rx_state = (reg & MAC_STATUS_RX_STATE_MASK) >> MAC_STATUS_RX_STATE_POS;

    return (tx_state <= MAC_TX_STATE_INIT) && (rx_state == MAC_RX_STATE_IDLE);
}

void hal_drv_radio_enable_efuse_write_data(uint8_t enable)
{
    ana_enable_efuse_write_data_er81xx(enable);
}

void hal_drv_radio_enable_prbs9(uint8_t enable)
{
    ana_enable_prbs9_er81xx(enable);
}

void hal_drv_radio_set_tx_csma(uint16_t duration, uint16_t thd, bool enable)
{
    mac_set_tx_csma_er81xx(duration, thd, enable);
}

uint32_t hal_drv_radio_get_tx_status(void)
{
    return mac_get_tx_status_er81xx();
}

#ifdef TARGET_LIB
RAM_TEXT void MAC_IRQHandler()
#else
WEAK_ISR RAM_TEXT void MAC_IRQHandler()
#endif
{
    mac_dispatch_fn_t fn = s_mac_dispatch;
    if (fn) {
        fn();
    }
}

