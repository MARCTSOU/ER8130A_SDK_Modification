#include "wise_radio_802154_api.h"

static WISE_RADIO_CFG_T radio_cfg_802154_915mhz = {
    .modulation = E_MOD_TYPE_GFSK,

    // channel configuration
    .ch_freq_min = 920800000, // Hz
    .ch_freq_max = 928000000, // Hz
    .ch_spacing  = 200000,    // Hz

    // modem configuration
    .deviation    = 125000, // Hz
    .data_rate    = E_DATA_RATE_250K,
    .preamble     = 0xAA, // pattern
    .preamble_len = 4,          // bytes

    .sync_word_len = 4,
    .syncword     = 0xC803DAE5, // will be send out MSB first

    //.phy_mode = E_PHY_802154,
};

static WISE_RADIO_PKT_FMT_T radio_pkt_fmt_802154 = {
    .pkt_type          = PKT_VARIABLE_LENGTH,
    .max_pkt_length    = 127,

    .phr =
    {
        .hdr_bytes         = 1, //
        .length_bit_size   = 8, // 8~12 bits
        .length_bit_offset = 0, // bit offset in header
    },
    
    .frame_format = (FRAME_FMT_PREAMBLE_EN | FRAME_FMT_SYNCWORD_EN | FRAME_FMT_HEADER_EN | FRAME_FMT_WHITENING_EN | FRAME_FMT_CRC_EN),
};

extern void _ieee802154_set_init(int8_t intf_idx);

int8_t wise_radio_ieee802154_init(int8_t intf_idx)
{
    WISE_STATUS status = WISE_FAIL;

    if (wise_radio_init(intf_idx) != WISE_SUCCESS) {
        goto finish;
    }

    wise_radio_config(intf_idx, &radio_cfg_802154_915mhz, &radio_pkt_fmt_802154);
    _ieee802154_set_init(intf_idx);

finish:
    return status;
}

void wise_radio_ieee802154_set_pan_id(int8_t intf_idx, uint16_t pan_id)
{
    hal_intf_radio_set_panid(intf_idx, pan_id);
}

void wise_radio_ieee802154_set_short_address(int8_t intf_idx, uint16_t short_addr)
{
    hal_intf_radio_set_short_addr(intf_idx, short_addr);
}

void wise_radio_ieee802154_set_long_address(int8_t intf_idx, const uint8_t *long_addr)
{
    hal_intf_radio_set_long_addr(intf_idx, long_addr);
}

