#include "wise_radio_ble_api.h"

#ifdef CHIP_RADIO_HAS_BLE
static int8_t _radio_ble_config(int8_t intf_idx, RADIO_INTF_CFG_T *intf_cfg)
{
    WISE_RADIO_CFG_T *p_radio_cfg = &intf_cfg->user_cfg;
    WISE_RADIO_PKT_FMT_T *pkt_fmt = &intf_cfg->pkt_fmt;
    RADIO_ADAPT_T *adapt          = (RADIO_ADAPT_T *)hal_intf_radio_get_adapt(intf_idx);
    RADIO_CFG_T *p_hal_radio      = &adapt->radio_cfg;
    uint8_t sync_len              = p_radio_cfg->sync_word_len;
    uint32_t DATA_RATE[]          = {12500, 50000, 100000, 125000, 200000, 250000, 500000, 1000000, 2000000};
    uint32_t MBUS_DR[]            = {4800, 32768, 125000};
    
    p_hal_radio->mod_type = p_radio_cfg->modulation;
    // pHalRadio->ch_freq = radioIntf->chMap[0];
    p_hal_radio->freq_devia    = p_radio_cfg->deviation;
    p_hal_radio->data_rate     = (p_radio_cfg->phy_mode == E_PHY_MBUS) ? MBUS_DR[p_radio_cfg->data_rate] : DATA_RATE[p_radio_cfg->data_rate];
    p_hal_radio->sync_word_len = sync_len;

    p_hal_radio->sync_word[0] = bit_reverse(p_radio_cfg->syncword1, ((sync_len > 4) ? 4 : sync_len));
    p_hal_radio->sync_word[1] = bit_reverse(p_radio_cfg->syncword2, ((sync_len > 4) ? (sync_len - 4) : 0));

    p_hal_radio->phy_mode = p_radio_cfg->phy_mode;
    p_hal_radio->pwr_mode = PWR_MODE_ACTIVITY;

    // pHalRadio->pwr_mode; ?

    p_hal_radio->frame_hw_opt = 0;

    if (pkt_fmt->frame_format & FRAME_FMT_PREAMBLE_EN) {
        p_hal_radio->frame_hw_opt |= FRAME_HW_PREAMBLE;
    }

    if (pkt_fmt->frame_format & FRAME_FMT_SYNCWORD_EN) {
        p_hal_radio->frame_hw_opt |= FRAME_HW_SYNC_WORD;
    }

    if (pkt_fmt->frame_format & FRAME_FMT_HEADER_EN) {
        p_hal_radio->frame_hw_opt |= FRAME_HW_PHR;
    }

    if (pkt_fmt->frame_format & FRAME_FMT_CRC_EN) {
        p_hal_radio->frame_hw_opt |= FRAME_HW_CRC;
    }

    if (pkt_fmt->frame_format & FRAME_FMT_WHITENING_EN) {
        p_hal_radio->frame_hw_opt |= FRAME_HW_WHITENING;
    }

    p_hal_radio->tx_pwr_lv  = intf_cfg->tx_pwr_level;
    p_hal_radio->pream_len  = p_radio_cfg->preamble_len;
    p_hal_radio->pream      = p_radio_cfg->preamble;
    p_hal_radio->rx_max_len = pkt_fmt->max_pkt_length;

    // WISE_LOG_DBG("sync %d %08x %08x\n", pHalRadio->sync_word_len,
    // pHalRadio->sync_word[0], pHalRadio->sync_word[1]);
    // WISE_LOG_DBG("freq=%lu\n", pHalRadio->ch_freq);

   // hal_intf_radio_init();

    if (hal_intf_radio_ble_init(intf_idx, p_hal_radio) != WISE_SUCCESS) {
        WISE_LOG_ERR("radio init fail\n");
        goto error;
    }

    return WISE_SUCCESS;

error:
    return WISE_FAIL;
}
#endif //CHIP_RADIO_HAS_BLE

WISE_STATUS wise_radio_ble_config(int8_t intf_idx, WISE_RADIO_CFG_T *cfg, WISE_RADIO_PKT_FMT_T *pkt_fmt)
{
#ifdef CHIP_RADIO_HAS_BLE
    WISE_STATUS status         = WISE_SUCCESS;
    RADIO_INTF_CFG_T *intf_cfg = &radio_intf_cfg[intf_idx];

    if ((!cfg) || (!pkt_fmt)) {
        debug_print("error: pkt_fmt is wrong\n");
        status = WISE_FAIL;
        goto error_return;
    }

    if (cfg->ch_freq_min > cfg->ch_freq_max) {
        debug_print("error: ch_freq_min > ch_freq_max\n");
        status = WISE_FAIL;
        goto error_return;
    }

    if (cfg->data_rate >= E_DATA_RATE_MAX) {
        debug_print("error: data_rate >= E_DATA_RATE_MAX\n");
        status = WISE_FAIL;
        goto error_return;
    }

    if (pkt_fmt->pkt_type == PKT_VARIABLE_LENGTH) {
        if ((phr_cfg->hdr_bytes == 0) || ((phr_cfg->hdr_bytes != 0) && (phr_cfg->length_bit_size == 0))) {
            debug_print("error: Invalid packet format\n");
            status = WISE_FAIL;
            goto error_return;
        }
    }

    intf_cfg->ch_num = 0;

    if ((cfg->ch_freq_min != 0) && (cfg->ch_freq_max != 0) && (cfg->ch_spacing != 0)) {
        uint32_t ch_freq = cfg->ch_freq_min;
        uint16_t ch_num  = (cfg->ch_freq_max - cfg->ch_freq_min) / cfg->ch_spacing + 1;

        if(intf_cfg->ch_map)
        {
            free(intf_cfg->ch_map);
            intf_cfg->ch_map = NULL;
        }

        intf_cfg->ch_map = (uint32_t*)malloc(sizeof(uint32_t) * ch_num);
        
        ch_num = 0;
        while (ch_freq <= cfg->ch_freq_max) {
            intf_cfg->ch_map[ch_num]  = ch_freq;
            ch_freq                  += cfg->ch_spacing;
            ch_num++;
        }

        intf_cfg->ch_num = ch_num;
    }

    // keep user config in our mind for later use
    memcpy(&intf_cfg->user_cfg, cfg, sizeof(WISE_RADIO_CFG_T));
    memcpy(&intf_cfg->pkt_fmt, pkt_fmt, sizeof(WISE_RADIO_PKT_FMT_T));

    if (phr_cfg->length_bit_size) {
        int i;

        for (i = 0; i < phr_cfg->length_bit_size; i++) {
            intf_cfg->phr_len_mask |= (1 << i);
        }
    }


    if(WISE_SUCCESS != _setup_sw_crc(intf_idx))
    {
        status = WISE_FAIL;
        goto error_return;
    }

    intf_cfg->intf_cfg_sts |= (RADIO_INTF_CFG_VALID | RADIO_INTF_FMT_VALID);

    if (intf_cfg->intf_cfg_sts & RADIO_INTF_BUF_VALID) {
        _setup_radio_buffer(intf_cfg);
    }

    _radio_ble_config(intf_idx, intf_cfg);

    intf_cfg->phy_init_mode = PHY_INIT_TRANSPARENT;
    
error_return:
    return status;
#else
    return WISE_FAIL;
#endif //CHIP_RADIO_HAS_BLE
}

