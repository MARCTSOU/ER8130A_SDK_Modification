#include <stdio.h>

#include "wise_core.h"
#include "wmbus_parameters.h"
#include "wise_radio_api.h"
#include "wise_radio_wmbus_api.h"
#include "util.h"

#ifdef CHIP_RADIO_HAS_W_MBUS

// Codec
typedef WISE_FRAME_CODEC_T wmbus_codec_t;

//GFSK bandwidth
enum
{
    WMBUS_GFSK_BW_0_25 = 0,   //0.25
    WMBUS_GFSK_BW_0_50,       //0.50
    WMBUS_GFSK_BW_0_75,       //0.75
    WMBUS_GFSK_BW_1_00,       //1.00
};

const wmbus_mode_param_t radioWmbusCfg[] = 
{
    // WMBUS MODE S1
    {
        .mode                               = WMBUS_MODE_S1,

        .m2o = 
        {
            .codec                          = E_FRAME_CODEC_MANCHESTER,

            .freq_typ_hz                    = 868300000,
            .fsk_deviation_typ_hz           = 50000,
            .data_rate                      = E_DATA_RATE_32P768K,
            .modulation                     = WMBUS_MOD_FSK,

            .preamble_len                   = 4,
            .preamble                       = 0xAA,
            .syncword_len                   = 2,
            .syncword                       = 0x7696,
        },

        .o2m                                = {WMBUS_PARAM_NA}, //NA
    },

    // WMBUS MODE S2
    {
        .mode                               = WMBUS_MODE_S2 | MBUS_MODE_FLAG_O2M,

        .m2o = 
        {
            .codec                          = E_FRAME_CODEC_MANCHESTER,

            .freq_typ_hz                    = 868300000,
            .fsk_deviation_typ_hz           = 50000,
            .data_rate                      = E_DATA_RATE_32P768K,
            .modulation                     = WMBUS_MOD_FSK,

            .preamble_len                   = 4,
            .preamble                       = 0xAA,
            .syncword_len                   = 2,
            .syncword                       = 0x7696,
        },

        .o2m =
        {
            .codec                          = E_FRAME_CODEC_MANCHESTER,
            
            .freq_typ_hz                    = 868300000,
            .fsk_deviation_typ_hz           = 50000,
            .data_rate                      = E_DATA_RATE_32P768K,
            .modulation                     = WMBUS_MOD_FSK,

            .preamble_len                   = 4,
            .preamble                       = 0xAA,
            .syncword_len                   = 2,
            .syncword                       = 0x7696,
        },
    },

    // WMBUS MODE T1
    {
        .mode                               = WMBUS_MODE_T1,

        .m2o = 
        {
            .codec                          = E_FRAME_CODEC_3OUTOF6,

            .freq_typ_hz                    = 868950000,
            .fsk_deviation_typ_hz           = 50000,
            .data_rate                      = E_DATA_RATE_100K,
            .modulation                     = WMBUS_MOD_FSK,

            .preamble_len                   = 4,
            .preamble                       = 0xAA,
            .syncword_len                   = 2,
            .syncword                       = 0x543D,
        },

        .o2m                                = {WMBUS_PARAM_NA}, //NA
    },

    // WMBUS MODE T2
    {
        .mode                               = WMBUS_MODE_T2 | MBUS_MODE_FLAG_O2M,

        .m2o = //E_FRAME_CODEC_3OUTOF6
        {
            .codec                          = E_FRAME_CODEC_3OUTOF6,

            .freq_typ_hz                    = 868950000,
            .fsk_deviation_typ_hz           = 50000,
            .data_rate                      = E_DATA_RATE_100K,
            .modulation                     = WMBUS_MOD_FSK,

            .preamble_len                   = 4,
            .preamble                       = 0xAA,
            .syncword_len                   = 2,
            .syncword                       = 0x543D,
        },

        .o2m = //E_FRAME_CODEC_MANCHESTER
        {
            .codec                          = E_FRAME_CODEC_MANCHESTER,

            .freq_typ_hz                    = 868300000,
            .fsk_deviation_typ_hz           = 50000,
            .data_rate                      = E_DATA_RATE_32P768K,
            .modulation                     = WMBUS_MOD_FSK,

            .preamble_len                   = 4,
            .preamble                       = 0xAA,
            .syncword_len                   = 2,
            .syncword                       = 0x7696,
        },
    },

    // WMBUS MODE C1
    {
        .mode                               = WMBUS_MODE_C1,

        .m2o =
        {
            .codec                          = E_FRAME_CODEC_NRZ,

            .freq_typ_hz                    = 868950000,
            .fsk_deviation_typ_hz           = 50000,
            .data_rate                      = E_DATA_RATE_100K,
            .modulation                     = WMBUS_MOD_FSK,

            .preamble_len                   = 4,
            .preamble                       = 0xAA,
            .syncword_len                   = 4,
            .syncword                       = 0x543D54CD, //format A
        },

        .o2m                                = {WMBUS_PARAM_NA}, //NA
    },

    // WMBUS MODE C2
    {
        .mode                               = WMBUS_MODE_C2 | MBUS_MODE_FLAG_O2M,

        .m2o =
        {
            .codec                          = E_FRAME_CODEC_NRZ,

            .freq_typ_hz                    = 868950000,
            .fsk_deviation_typ_hz           = 50000,
            .data_rate                      = E_DATA_RATE_100K,
            .modulation                     = WMBUS_MOD_FSK,

            .preamble_len                   = 4,
            .preamble                       = 0xAA,
            .syncword_len                   = 4,
            .syncword                       = 0x543D54CD, //format A,
        },

        .o2m =
        {
            .codec                          = E_FRAME_CODEC_NRZ,

            .freq_typ_hz                    = 869525000,
            .fsk_deviation_typ_hz           = 25000,
            .data_rate                      = E_DATA_RATE_50K,
            .modulation                     = WMBUS_MOD_GFSK,

            .preamble_len                   = 4,
            .preamble                       = 0xAA,
            .syncword_len                   = 4,
            .syncword                       = 0x543D54CD, //format A,
        },
    },

    // WMBUS MODE R2
    {
        .mode                               = WMBUS_MODE_R2 | MBUS_MODE_FLAG_O2M,

        .m2o = 
        {
            .codec                          = E_FRAME_CODEC_MANCHESTER,

            .freq_typ_hz                    = 868330000,
            .fsk_deviation_typ_hz           = 6000,
            .data_rate                      = E_DATA_RATE_4P8K,
            .modulation                     = WMBUS_MOD_FSK,

            .preamble_len                   = 4,
            .preamble                       = 0xAA,
            .syncword_len                   = 2,
            .syncword                       = 0x7696,
        },

        .o2m = 
        {
            .codec                          = E_FRAME_CODEC_MANCHESTER,

            .freq_typ_hz                    = 868330000,
            .fsk_deviation_typ_hz           = 6000,
            .data_rate                      = E_DATA_RATE_4P8K,
            .modulation                     = WMBUS_MOD_FSK,

            .preamble_len                   = 4,
            .preamble                       = 0xAA,
            .syncword_len                   = 2,
            .syncword                       = 0x7696,
        },
    },
};


static const wmbus_mode_n_channel_index_info_t wmbus_mode_n_channel_table[WMBUS_N_CHANNEL_COUNT] = {
    //subband           index   base_freq   spacing gfsk_bps    4gfsk_bps   tolerance   ch_range    tx_pwr  tx_duty(0.0001%)
    { WMBUS_SUBBAND_A,  1,      169406250,  12500,  2400,       0,          2000,       5,          500,    100000},
    { WMBUS_SUBBAND_A,  2,      169406250,  12500,  4800,       0,          1500,       5,          500,    100000},
    { WMBUS_SUBBAND_A,  3,      169406250,  12500,  0,          6400,       1500,       5,          500,    100000},
    { WMBUS_SUBBAND_A,  4,      169437500,  50000,  0,          19200,      2500,       0,          500,    100000},

    { WMBUS_SUBBAND_B,  5,      169481250,  12500,  2400,       0,          2000,       0,          10,     1000},
    { WMBUS_SUBBAND_B,  6,      169481250,  12500,  4800,       0,          1500,       0,          10,     1000},

    { WMBUS_SUBBAND_C,  7,      169493750,  12500,  2400,       0,          1500,       7,          10,     10},
    { WMBUS_SUBBAND_C,  8,      169493750,  12500,  4800,       0,          1500,       7,          10,     10},
    { WMBUS_SUBBAND_C,  9,      169493750,  12500,  0,          6400,       1500,       7,          10,     10},

    { WMBUS_SUBBAND_D,  10,     169593750,  12500,  2400,       0,          2000,       17,         10,     1000},
    { WMBUS_SUBBAND_D,  11,     169593750,  12500,  4800,       0,          1500,       17,         10,     1000},
    { WMBUS_SUBBAND_D,  12,     169593750,  12500,  0,          6400,       1500,       17,         10,     1000},
    { WMBUS_SUBBAND_D,  13,     169625000,  50000,  0,          19200,      2500,       3,          10,     1000}
};

static const wmbus_mode_n_modulation_t wmbus_mode_n_modulation_table[] = {
    //data_rate dev_min dev_typ dev_max gfsk_bw             symbol_tolerance    preamble_len                sync_len            postemble_len
    { 2400,     1680,   2400,   3120,   WMBUS_GFSK_BW_0_50, 100,                WMBUS_N_PREAMBLE_LEN_MIN,   WMBUS_N_SYNC_MIN,   0},
    { 4800,     1680,   2400,   3120,   WMBUS_GFSK_BW_0_50, 100,                WMBUS_N_PREAMBLE_LEN_MIN,   WMBUS_N_SYNC_MIN,   0},
    { 6400,     2240,   1060,   4160,   WMBUS_GFSK_BW_0_50, 100,                WMBUS_N_PREAMBLE_LEN_MIN,   WMBUS_N_SYNC_MIN,   0},
    { 19200,    5040,   2400,   9360,   WMBUS_GFSK_BW_0_50, 100,                WMBUS_N_PREAMBLE_LEN_MIN,   WMBUS_N_SYNC_MIN,   0}
};

const wmbus_mode_n_channel_index_info_t* wmbus_mode_n_get_channel_info(uint8_t index);
uint32_t wmbus_mode_n_get_center_frequency(uint8_t index, uint8_t n);
void wmbus_mode_n_dump_channel_properties(void);
const wmbus_mode_n_modulation_t* wmbus_mode_n_find_modulation(uint16_t data_rate_bps);
void wmbus_mode_n_print_modulation(const wmbus_mode_n_modulation_t* modulation);
void dump_mode_freq_parameters(void);

extern uint16_t _wmbus_gen_sync_pattern(wmbus_mode_t mode, uint8_t *buffer);

const wmbus_mode_n_channel_index_info_t* wmbus_mode_n_get_channel_info(uint8_t index)
{
    for (int i = 0; i < WMBUS_N_CHANNEL_COUNT; ++i) {
        if (wmbus_mode_n_channel_table[i].index == index) {
            return &wmbus_mode_n_channel_table[i];
        }
    }
    return 0;
}

uint32_t wmbus_mode_n_get_center_frequency(uint8_t index, uint8_t n)
{
	const wmbus_mode_n_channel_index_info_t* chan_info = NULL;
    chan_info = wmbus_mode_n_get_channel_info(index);

    if (!chan_info || n > chan_info->channel_range) {
        return 0;
    }
    return chan_info->base_frequency_hz + (n * chan_info->channel_spacing_hz);
}

void wmbus_mode_n_dump_channel_properties(void){
    debug_print("WMBus Mode N - Frequency Mapping Test\n");

    for (uint8_t index = 1; index <= WMBUS_N_CHANNEL_COUNT; ++index) {
        const wmbus_mode_n_channel_index_info_t* info = wmbus_mode_n_get_channel_info(index);
        if (!info) continue;

        debug_print("Sub-band %c, Index %u\n", 'A' + info->subband, info->index);
        debug_print("  Base Freq: %lu Hz, Spacing: %lu Hz\n", info->base_frequency_hz, info->channel_spacing_hz);
        debug_print("  GFSK: %lu bps, 4GFSK: %lu bps, Tolerance: %lu Hz\n",
               info->gfsk_bps, info->four_gfsk_bps, info->freq_tolerance_hz);

        for (uint8_t n = 0; n <= info->channel_range; ++n) {
            uint32_t freq = wmbus_mode_n_get_center_frequency(index, n);
            debug_print(" n=%d -> center freq = %lu Hz\n", n, freq);
        }
        debug_print("Tx power: %lu, Tx duty cycle: %lu \n",info->tx_power_mw, info->tx_duty_cycle);
        debug_print("\n");
    }
}

const wmbus_mode_n_modulation_t* wmbus_mode_n_find_modulation(uint16_t data_rate_bps) {
    for (int i = 0; i < sizeof(wmbus_mode_n_modulation_table)/sizeof(wmbus_mode_n_modulation_table[0]); ++i) {
        if (wmbus_mode_n_modulation_table[i].data_rate_bps == data_rate_bps)
            return &wmbus_mode_n_modulation_table[i];
    }
    return NULL;
}

void wmbus_mode_n_print_modulation(const wmbus_mode_n_modulation_t* t) {
    if (!t) {
        debug_print("Timing not found\n");
        return;
    }
    debug_print("Data rate: %lu bps\n", t->data_rate_bps);
    debug_print("Deviation: min=%lu Hz, typ=%lu Hz, max=%lu Hz\n", t->deviation_hz_min, t->deviation_hz_typ, t->deviation_hz_max);
    debug_print("BT: %d\n", t->gfsk_relative_bw_0_5_0);
    debug_print("Bit/symbol tolerance: %lu ppm\n", t->bit_symbol_tolerance_ppm);
    debug_print("Preamble length: %u bits\n", t->preamble_length_bits);
    debug_print("Sync length: %u bits\n", t->sync_length_bits);
    debug_print("Postamble length: %u bits\n", t->postamble_length_bits);
}

#endif //CHIP_RADIO_HAS_W_MBUS

