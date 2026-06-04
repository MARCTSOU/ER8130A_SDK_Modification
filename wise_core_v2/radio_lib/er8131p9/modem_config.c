#include "hal_drv_radio.h"
#include "modem_config.h"

const uint32_t bbp_basic_setting[8][2] = {
    { 0x400280D0, 0x003F3F05 },
    { 0x4002819C, 0x6A855E04 },
    { 0x400281A8, 0x00000045 },
    { 0x400281B4, 0x00000000 },
    { 0x400281FC, 0x80036000 },
    { 0x4002827C, 0x00664400 },
    { 0x40028304, 0x00000010 },
    { 0x40028308, 0x0000002D },
};

const uint32_t bbp_gain_table[35][2] = {
    { 0x4002815C, 0x11110000 },
    { 0x40028160, 0x11111111 },
    { 0x40028164, 0x11111111 },
    { 0x40028168, 0x11111111 },
    { 0x4002816C, 0x00000000 },
    { 0x40028170, 0x33300000 },
    { 0x40028174, 0x33333333 },
    { 0x40028178, 0x33333333 },
    { 0x4002817C, 0x43216543 },
    { 0x40028180, 0x32198765 },
    { 0x40028184, 0x65487654 },
    { 0x40028188, 0xCCCBA987 },
    { 0x4002818C, 0x66666666 },
    { 0x40028190, 0x44466666 },
    { 0x40028194, 0x77744444 },
    { 0x40028198, 0x77777777 },
    { 0x400281BC, 0x000EFFF3 },
    { 0x400281C0, 0x003C0024 },
    { 0x400281C4, 0x00600048 },
    { 0x400281C8, 0x00930078 },
    { 0x400281CC, 0x00C000A8 },
    { 0x400281D0, 0x00F000D8 },
    { 0x400281D4, 0x012A0108 },
    { 0x400281D8, 0x015A0142 },
    { 0x400281DC, 0x018A0175 },
    { 0x400281E0, 0x01BA01A2 },
    { 0x400281E4, 0x01F801D2 },
    { 0x400281E8, 0x02280210 },
    { 0x400281EC, 0x02580240 },
    { 0x400281F0, 0x0285026D },
    { 0x400281F4, 0x02B2029D },
    { 0x400281F8, 0x02B202B2 },
    { 0x40028250, 0x00000000 },
    { 0x40028254, 0x76543210 },
    { 0x40028258, 0x77777777 },
};

const uint32_t rxlpf_h0p5_OSR16_S1011[][2] = {
    { 0x40028108, 0xFCDF8BE1 },
    { 0x4002810C, 0x080053FB },
    { 0x40028110, 0x2183003E },
    { 0x40028114, 0x3A4670AC },
    { 0x40028118, 0x700800FA },
};

const uint32_t rxlpf_h0p5_OSR8_S1011[][2] = {
    { 0x40028108, 0x0440780A },
    { 0x4002810C, 0xF41F7807 },
    { 0x40028110, 0xF91DCBB8 },
    { 0x40028114, 0x4CC5B03D },
    { 0x40028118, 0x700DA992 },
};

const uint32_t rxlpf_h1_OSR16_S1011[][2] = {
    { 0x40028108, 0xF55F03E4 },
    { 0x4002810C, 0xF91E9BCF },
    { 0x40028110, 0x19817802 },
    { 0x40028114, 0x4386E8A3 },
    { 0x40028118, 0x7009D12F },
};

const uint32_t rxlpf_h1_OSR8_S1010[][2] = {
    { 0x40028108, 0xFFDFE3FE },
    { 0x4002810C, 0x04408006 },
    { 0x40028110, 0xF39F1800 },
    { 0x40028114, 0x26415BE1 },
    { 0x40028118, 0x600930FD },
};

const uint32_t rxlpf_h2_OSR16_S1011[][2] = {
    { 0x40028108, 0x03805005 },
    { 0x4002810C, 0xF7DFD00A },
    { 0x40028110, 0xF85DFBC5 },
    { 0x40028114, 0x4CC57835 },
    { 0x40028118, 0x700E0199 },
};

const uint32_t rxlpf_h2_OSR8_S1010[][2] = {
    { 0x40028108, 0x04C08803 },
    { 0x4002810C, 0xFB9F5002 },
    { 0x40028110, 0x00815814 },
    { 0x40028114, 0x171E13B9 },
    { 0x40028118, 0x600CE135 },
};

const uint32_t rxlpf_h3_OSR8_S109[][2] = {
    { 0x40028108, 0x008003FF },
    { 0x4002810C, 0x021FEBFD },
    { 0x40028110, 0x025F7801 },
    { 0x40028114, 0xF75ED81B },
    { 0x40028118, 0x5009309D },
};

const uint32_t rxlpf_h4_OSR16_S1010[][2] = {
    { 0x40028108, 0xFD9FF001 },
    { 0x4002810C, 0x031FB3EF },
    { 0x40028110, 0xF740801F },
    { 0x40028114, 0x1F1F5BBB },
    { 0x40028118, 0x600B6123 },
};

const uint32_t rxlpf_h4_OSR8_S109[][2] = {
    { 0x40028108, 0xFD5F03F7 },
    { 0x4002810C, 0xFD1FC812 },
    { 0x40028110, 0xFA9FC815 },
    { 0x40028114, 0xEF9FC026 },
    { 0x40028118, 0x500A6891 },
};

const uint32_t rxlpf_M2O_H1_filter[][2] = {
    { 0x40028108, 0xFFDFE3FE },
    { 0x4002810C, 0x04408006 },
    { 0x40028110, 0xF39F1800 },
    { 0x40028114, 0x26415BE1 },
    { 0x40028118, 0x600930FD },
};

const uint32_t rxlpf_O2M_H3_filter[][2] = {
    { 0x40028108, 0x009FF800 },
    { 0x4002810C, 0x00C013FE },
    { 0x40028110, 0xFD007BF7 },
    { 0x40028114, 0xED0133FA },
    { 0x40028118, 0x500C386C },
};

const uint32_t rxlpf_R_mode_S109[][2] = {
    { 0x40028108, 0x00000000 },
    { 0x4002810C, 0xFF001BFF },
    { 0x40028110, 0xFB405000 },
    { 0x40028114, 0xED80A00D },
    { 0x40028118, 0x500B707D },
};

const uint32_t phy_dr100000_h0p5_config[][2] = {
    { 0x400280D0, 0x003F0F05 }, // pe_edpwrthr = 63, pe_pwr_raise_thres_en = 0
    { 0x40028158, 0x00001F40 }, // agc_timeout_max = 8000
    { 0x400281A4, 0x0002FF60 }, // ed_thres = -20.0
    { 0x40028200, 0x000C001F }, // initial_gain_index = 31
    { 0x40028208, 0x06068577 }, // inband_pwr_win_size = 7, tot_pwr_win_size = 7
};

const uint32_t phy_dr100000_h1_config[][2] = {
    { 0x400280D0, 0x003F0F05 }, // pe_edpwrthr = 63, pe_pwr_raise_thres_en = 0
    { 0x40028158, 0x00001F40 }, // agc_timeout_max = 8000
    { 0x400281A4, 0x0002FF60 }, // ed_thres = -20.0
    { 0x40028200, 0x000C001F }, // initial_gain_index = 31
    { 0x40028208, 0x06068577 }, // inband_pwr_win_size = 7, tot_pwr_win_size = 7
};

const uint32_t phy_dr1000000_h0p5_config[][2] = {
    { 0x400280D0, 0x003F0805 }, // pe_edpwrthr = 63, pe_pwr_raise_thres_en = 0
    { 0x400280F0, 0x17341800 },
    { 0x40028158, 0x00000640 }, // agc_timeout_max = 1600
    { 0x400281A4, 0x0002FF68 }, // ed_thres = -19.0
    { 0x400281B4, 0x0000FFB0 },
    { 0x40028200, 0x000C001A }, // initial_gain_index = 26
    { 0x40028208, 0x06068544 }, // inband_pwr_win_size = 4, tot_pwr_win_size = 4
    { 0x4002827C, 0x006E4400 },
    { 0x4002830C, 0x0000F200 },
};

const uint32_t phy_dr12500_h0p5_config[][2] = {
    { 0x400280D0, 0x003F0F05 }, // pe_edpwrthr = 63, pe_pwr_raise_thres_en = 0
    { 0x40028158, 0x00014000 }, // agc_timeout_max = 81920
    { 0x400281A4, 0x0002FF28 }, // ed_thres = -27.0
    { 0x40028200, 0x0008001F }, // initial_gain_index = 31
    { 0x40028208, 0x060685AA }, // inband_pwr_win_size = 10, tot_pwr_win_size = 10
    { 0x4002825C, 0x14600172 },
    { 0x40028260, 0x07D006C0 },
    { 0x40028264, 0x0BA00E8E },
    { 0x40028268, 0x08300940 },
    { 0x4002826C, 0x1FB51FDB },
    { 0x40028270, 0x1F6A1F90 },
    { 0x40028274, 0x004B0025 },
    { 0x40028278, 0x00960070 },
    { 0x4002827C, 0x0087F000 },
    { 0x40028304, 0x00000000 },
    { 0x4002830C, 0x0000F200 },
};

const uint32_t phy_dr12500_h4_config[][2] = {
    { 0x400280A8, 0x6F80370E },
    { 0x400280D0, 0x003F3F05 }, // pe_edpwrthr = 63, pe_pwr_raise_thres_en = 0
    { 0x40028108, 0xFD5F03F7 },
    { 0x4002810C, 0xFD1FC812 },
    { 0x40028110, 0xFA9FC815 },
    { 0x40028114, 0xEF9FC026 },
    { 0x40028118, 0x500A6891 },
    { 0x40028158, 0x00014000 }, // agc_timeout_max = 81920
    { 0x400281A4, 0x0002FF50 }, // ed_thres = -22.0
    { 0x400281FC, 0x80016000 },
    { 0x40028200, 0x000C001F }, // initial_gain_index = 31
    { 0x40028208, 0x060685AA }, // inband_pwr_win_size = 10, tot_pwr_win_size = 10
    { 0x4002825C, 0x122600AF },
    { 0x40028260, 0x041A0320 },
    { 0x40028264, 0x0DDA0F51 },
    { 0x40028268, 0x0BE60CE0 },
    { 0x4002826C, 0x1F6A1FB5 },
    { 0x40028270, 0x1ED41FEF },
    { 0x40028274, 0x0096004B },
    { 0x40028278, 0x012C00E1 },
    { 0x4002827C, 0x00864000 },
    { 0x40028304, 0x00000000 },
    { 0x40028430, 0x00000002 },
};

const uint32_t phy_dr125000_h0p5_config[][2] = {
    { 0x400280D0, 0x003F0F05 }, // pe_edpwrthr = 63, pe_pwr_raise_thres_en = 0
    { 0x40028158, 0x00002000 }, // agc_timeout_max = 8192
    { 0x400281A4, 0x0002FF60 }, // ed_thres = -20.0
    { 0x40028200, 0x0008001F }, // initial_gain_index = 31
    { 0x40028208, 0x06068566 }, // inband_pwr_win_size = 6, tot_pwr_win_size = 6
};

const uint32_t phy_dr125000_h1_config[][2] = {
    { 0x400280D0, 0x003F0F05 }, // pe_edpwrthr = 63, pe_pwr_raise_thres_en = 0
    { 0x40028158, 0x00002000 }, // agc_timeout_max = 8192
    { 0x400281A4, 0x0002FF60 }, // ed_thres = -20.0
    { 0x40028200, 0x0008001F }, // initial_gain_index = 31
    { 0x40028208, 0x06068566 }, // inband_pwr_win_size = 6, tot_pwr_win_size = 6
};

const uint32_t phy_dr250000_h0p5_config[][2] = {
    { 0x400280D0, 0x003F0F05 }, // pe_edpwrthr = 63, pe_pwr_raise_thres_en = 0
    { 0x40028158, 0x00001000 }, // agc_timeout_max = 4096
    { 0x400281A4, 0x0002FF78 }, // ed_thres = -17.0
    { 0x40028200, 0x0008001F }, // initial_gain_index = 31
    { 0x40028208, 0x06068555 }, // inband_pwr_win_size = 5, tot_pwr_win_size = 5
};

const uint32_t phy_dr250000_h1_config[][2] = {
    { 0x400280D0, 0x003F0F05 }, // pe_edpwrthr = 63, pe_pwr_raise_thres_en = 0
    { 0x40028158, 0x00001000 }, // agc_timeout_max = 4096
    { 0x400281A4, 0x0002FF78 }, // ed_thres = -17.0
    { 0x40028200, 0x0008001F }, // initial_gain_index = 31
    { 0x40028208, 0x06068555 }, // inband_pwr_win_size = 5, tot_pwr_win_size = 5
};

const uint32_t phy_dr50000_h0p5_config[][2] = {
    { 0x400280D0, 0x003F0F05 }, // pe_edpwrthr = 63, pe_pwr_raise_thres_en = 0
    { 0x40028158, 0x00005000 }, // agc_timeout_max = 20480
    { 0x400281A4, 0x0002FF48 }, // ed_thres = -23.0
    { 0x40028200, 0x0008001F }, // initial_gain_index = 31
    { 0x40028208, 0x06068588 }, // inband_pwr_win_size = 8, tot_pwr_win_size = 8
    { 0x4002830C, 0x0000F200 },
};

const uint32_t phy_dr50000_h1_config[][2] = {
    { 0x400280D0, 0x003F0F05 }, // pe_edpwrthr = 63, pe_pwr_raise_thres_en = 0
    { 0x40028158, 0x00005000 }, // agc_timeout_max = 20480
    { 0x400281A4, 0x0002FF48 }, // ed_thres = -23.0
    { 0x40028200, 0x0008001F }, // initial_gain_index = 31
    { 0x40028208, 0x06068588 }, // inband_pwr_win_size = 8, tot_pwr_win_size = 8
    { 0x4002830C, 0x0000F200 },
};

const uint32_t phy_dr500000_h0p5_config[][2] = {
    { 0x400280D0, 0x003F0805 }, // pe_edpwrthr = 63, pe_pwr_raise_thres_en = 0
    { 0x40028158, 0x00000640 }, // agc_timeout_max = 1600
    { 0x400281A4, 0x0002FF60 }, // ed_thres = -20.0
    { 0x40028200, 0x000C001A }, // initial_gain_index = 26
    { 0x40028208, 0x06068544 }, // inband_pwr_win_size = 4, tot_pwr_win_size = 4
};

const uint32_t phy_dr500000_h1_config[][2] = {
    { 0x400280D0, 0x003F0805 }, // pe_edpwrthr = 63, pe_pwr_raise_thres_en = 0
    { 0x40028158, 0x00000640 }, // agc_timeout_max = 1600
    { 0x400281A4, 0x0002FF60 }, // ed_thres = -20.0
    { 0x40028200, 0x000C001A }, // initial_gain_index = 26
    { 0x40028208, 0x06068544 }, // inband_pwr_win_size = 4, tot_pwr_win_size = 4
};

const uint32_t phy_mbus_c_dr100000_h1_config[][2] = {
    { 0x400280A8, 0x6F80370C },
    { 0x400280B0, 0x041900D2 },
    { 0x40028104, 0x0007CC00 },
    { 0x40028158, 0x00001F40 }, // agc_timeout_max = 8000
    { 0x400281A4, 0x0002FF38 }, // ed_thres = -25.0
    { 0x400281FC, 0x80028CE6 },
    { 0x40028200, 0x000C001A }, // initial_gain_index = 26
    { 0x40028204, 0x00401060 },
    { 0x40028208, 0x06068566 }, // inband_pwr_win_size = 6, tot_pwr_win_size = 6
    { 0x4002825C, 0x11380069 },
    { 0x40028260, 0x02D00204 },
    { 0x40028264, 0x0EC80F97 },
    { 0x40028268, 0x0D300DFC },
    { 0x4002826C, 0x1EB81F5C },
    { 0x40028270, 0x1D711E14 },
    { 0x40028274, 0x014800A4 },
    { 0x40028278, 0x028F01EC },
    { 0x4002827C, 0x0087F000 },
    { 0x40028304, 0x00000000 },
    { 0x40028310, 0xB000029B },
    { 0x40028314, 0x00000052 },
    { 0x4002831C, 0x0001487F },
    { 0x4002831C, 0x00004B7F },
    { 0x40028320, 0x032C021F },
    { 0x40028430, 0x00000001 },
};

const uint32_t phy_mbus_c_dr50000_h1_config[][2] = {
    { 0x400280A8, 0x6F80370C },
    { 0x400280B0, 0x041900D2 },
    { 0x400280F0, 0x17341000 },
    { 0x40028104, 0x0007CC00 },
    { 0x40028158, 0x00005000 }, // agc_timeout_max = 20480
    { 0x4002819C, 0x6A855E03 },
    { 0x400281A4, 0x0002FF48 }, // ed_thres = -23.0
    { 0x400281FC, 0x80028CE6 },
    { 0x40028200, 0x0008001F }, // initial_gain_index = 31
    { 0x40028208, 0x06068588 }, // inband_pwr_win_size = 8, tot_pwr_win_size = 8
    { 0x4002825C, 0x126300CB },
    { 0x40028260, 0x055A03F8 },
    { 0x40028264, 0x0D9DDF35 },
    { 0x40028268, 0x0AA60C08 },
    { 0x4002826C, 0x1F5C1FAE },
    { 0x40028270, 0x1EB81F0A },
    { 0x40028274, 0x00A40052 },
    { 0x40028278, 0x014800F6 },
    { 0x4002827C, 0x0087F000 },
    { 0x40028304, 0x00000000 },
    { 0x4002830C, 0x0000F200 },
    { 0x40028310, 0xB00003E8 },
    { 0x40028314, 0x00000052 },
    { 0x4002831C, 0x0001487F },
};

const uint32_t phy_mbus_r_dr4800_h2p5_config[][2] = {
    { 0x400280A8, 0x6F80370E },
    { 0x400280B0, 0x041900D2 },
    { 0x40028104, 0x0003CC00 },
    { 0x40028158, 0x0004B000 }, // agc_timeout_max = 307200
    { 0x400281A4, 0x0002FF28 }, // ed_thres = -27.0
    { 0x400281FC, 0x80024000 },
    { 0x40028200, 0x000C001F }, // initial_gain_index = 31
    { 0x40028204, 0x01001060 },
    { 0x40028208, 0x060685CC }, // inband_pwr_win_size = 12, tot_pwr_win_size = 12
    { 0x4002825C, 0x12EE00FA },
    { 0x40028260, 0x03520352 },
    { 0x40028264, 0x0D120F06 },
    { 0x40028268, 0x0CAE0CAE },
    { 0x4002826C, 0x1FAE1FD7 },
    { 0x40028270, 0x1F5C1F85 },
    { 0x40028274, 0x00520029 },
    { 0x40028278, 0x00A4007B },
    { 0x4002827C, 0x00864000 },
    { 0x40028304, 0x00000000 },
    { 0x4002830C, 0x0000F200 },
    { 0x40028310, 0x3C00039B },
    { 0x40028318, 0x00000150 },
    { 0x40028320, 0x03AD0389 },
    { 0x40028430, 0x00000002 },
};

const uint32_t phy_mbus_s_dr32768_h3_config[][2] = {
    { 0x400280A8, 0x6F80370C },
    { 0x400280B0, 0x041900D2 },
    { 0x40028104, 0x0003CC00 },
    { 0x40028158, 0x00005198 }, // agc_timeout_max = 20888
    { 0x400281A4, 0x0002FEF8 }, // ed_thres = -33.0
    { 0x400281FC, 0x80024000 },
    { 0x40028200, 0x000C001A }, // initial_gain_index = 26
    { 0x40028204, 0x01001060 },
    { 0x40028208, 0x06068588 }, // inband_pwr_win_size = 8, tot_pwr_win_size = 8
    { 0x4002825C, 0x11980087 },
    { 0x40028260, 0x03BE02B3 },
    { 0x40028264, 0x0E680F79 },
    { 0x40028268, 0x0C420D4D },
    { 0x4002826C, 0x1EB81F5C },
    { 0x40028270, 0x1D711E14 },
    { 0x40028274, 0x014800A4 },
    { 0x40028278, 0x028F01EC },
    { 0x4002827C, 0x00864000 },
    { 0x40028304, 0x00000000 },
    { 0x4002830C, 0x0000F200 },
    { 0x40028310, 0xBC00044E },
    { 0x40028318, 0x00000150 },
    { 0x40028320, 0x04660437 },
    { 0x40028430, 0x00000002 },
};

const uint32_t phy_mbus_t_dr100000_h1_config[][2] = {
    { 0x400280A8, 0x6F80370C },
    { 0x400280B0, 0x041900D2 },
    { 0x40028104, 0x0003CC00 },
    { 0x40028158, 0x00001F40 }, // agc_timeout_max = 8000
    { 0x400281A4, 0x0002FF70 }, // ed_thres = -18.0
    { 0x400281FC, 0x80028CE6 },
    { 0x40028200, 0x000C001F }, // initial_gain_index = 31
    { 0x40028204, 0x00401060 },
    { 0x40028208, 0x06068566 }, // inband_pwr_win_size = 6, tot_pwr_win_size = 6
    { 0x4002825C, 0x11380069 },
    { 0x40028260, 0x02D00204 },
    { 0x40028264, 0x0EC80F97 },
    { 0x40028268, 0x0D300DFC },
    { 0x4002826C, 0x1EB81F5C },
    { 0x40028270, 0x1D711E14 },
    { 0x40028274, 0x014800A4 },
    { 0x40028278, 0x028F01EC },
    { 0x4002827C, 0x0087F000 },
    { 0x40028304, 0x00000000 },
    { 0x40028310, 0xBC00029B },
    { 0x40028318, 0x00000150 },
    { 0x40028320, 0x032C021F },
    { 0x40028430, 0x00000001 },
};

const uint32_t phy_mbus_t_dr32768_h3_config[][2] = {
    { 0x400280A8, 0x6F80370C },
    { 0x400280B0, 0x041900D2 },
    { 0x40028104, 0x0003CC00 },
    { 0x40028158, 0x00005198 }, // agc_timeout_max = 20888
    { 0x400281A4, 0x0002FEF8 }, // ed_thres = -33.0
    { 0x400281FC, 0x80024000 },
    { 0x40028200, 0x000C001A }, // initial_gain_index = 26
    { 0x40028204, 0x01001060 },
    { 0x40028208, 0x06068588 }, // inband_pwr_win_size = 8, tot_pwr_win_size = 8
    { 0x4002825C, 0x11980087 },
    { 0x40028260, 0x03BE02B3 },
    { 0x40028264, 0x0E680F79 },
    { 0x40028268, 0x0C420D4D },
    { 0x4002826C, 0x1EB81F5C },
    { 0x40028270, 0x1D711E14 },
    { 0x40028274, 0x014800A4 },
    { 0x40028278, 0x028F01EC },
    { 0x4002827C, 0x00864000 },
    { 0x40028304, 0x00000000 },
    { 0x4002830C, 0x0000F200 },
    { 0x40028310, 0xBC00044E },
    { 0x40028318, 0x00000150 },
    { 0x40028320, 0x04660437 },
    { 0x40028430, 0x00000002 },
};

MODIDX_CSR_CFG phy_12500_csrcfgs[] = {
    { MOD_IDX_0P5, phy_dr12500_h0p5_config, sizeof(phy_dr12500_h0p5_config)/sizeof(phy_dr12500_h0p5_config[0]), rxlpf_h0p5_OSR16_S1011 },
    { MOD_IDX_4, phy_dr12500_h4_config, sizeof(phy_dr12500_h4_config)/sizeof(phy_dr12500_h4_config[0]), rxlpf_h4_OSR16_S1010 }
};
MODIDX_CSR_CFG phy_50000_csrcfgs[] = {
    { MOD_IDX_0P5, phy_dr50000_h0p5_config, sizeof(phy_dr50000_h0p5_config)/sizeof(phy_dr50000_h0p5_config[0]), rxlpf_h0p5_OSR8_S1011 },
    { MOD_IDX_1, phy_dr50000_h1_config, sizeof(phy_dr50000_h1_config)/sizeof(phy_dr50000_h1_config[0]), rxlpf_h1_OSR8_S1010 }
};
MODIDX_CSR_CFG phy_100000_csrcfgs[] = {
    { MOD_IDX_0P5, phy_dr100000_h0p5_config, sizeof(phy_dr100000_h0p5_config)/sizeof(phy_dr100000_h0p5_config[0]), rxlpf_h0p5_OSR8_S1011 },
    { MOD_IDX_1, phy_dr100000_h1_config, sizeof(phy_dr100000_h1_config)/sizeof(phy_dr100000_h1_config[0]), rxlpf_h1_OSR8_S1010 }
};
MODIDX_CSR_CFG phy_125000_csrcfgs[] = {
    { MOD_IDX_0P5, phy_dr125000_h0p5_config, sizeof(phy_dr125000_h0p5_config)/sizeof(phy_dr125000_h0p5_config[0]), rxlpf_h0p5_OSR8_S1011 },
    { MOD_IDX_1, phy_dr125000_h1_config, sizeof(phy_dr125000_h1_config)/sizeof(phy_dr125000_h1_config[0]), rxlpf_h1_OSR8_S1010 }
};
MODIDX_CSR_CFG phy_250000_csrcfgs[] = {
    { MOD_IDX_0P5, phy_dr250000_h0p5_config, sizeof(phy_dr250000_h0p5_config)/sizeof(phy_dr250000_h0p5_config[0]), rxlpf_h0p5_OSR8_S1011 },
    { MOD_IDX_1, phy_dr250000_h1_config, sizeof(phy_dr250000_h1_config)/sizeof(phy_dr250000_h1_config[0]), rxlpf_h1_OSR8_S1010 }
};
MODIDX_CSR_CFG phy_500000_csrcfgs[] = {
    { MOD_IDX_0P5, phy_dr500000_h0p5_config, sizeof(phy_dr500000_h0p5_config)/sizeof(phy_dr500000_h0p5_config[0]), rxlpf_h0p5_OSR8_S1011 },
    { MOD_IDX_1, phy_dr500000_h1_config, sizeof(phy_dr500000_h1_config)/sizeof(phy_dr500000_h1_config[0]), rxlpf_h1_OSR8_S1010 }
};
MODIDX_CSR_CFG phy_1000000_csrcfgs[] = {
    { MOD_IDX_0P5, phy_dr1000000_h0p5_config, sizeof(phy_dr1000000_h0p5_config)/sizeof(phy_dr1000000_h0p5_config[0]), rxlpf_h0p5_OSR8_S1011 }
};
MODIDX_CSR_CFG phy_mbus_c_50000_csrcfgs[] = {
    { MOD_IDX_1, phy_mbus_c_dr50000_h1_config, sizeof(phy_mbus_c_dr50000_h1_config)/sizeof(phy_mbus_c_dr50000_h1_config[0]), rxlpf_h1_OSR8_S1010 }
};
MODIDX_CSR_CFG phy_mbus_c_100000_csrcfgs[] = {
    { MOD_IDX_1, phy_mbus_c_dr100000_h1_config, sizeof(phy_mbus_c_dr100000_h1_config)/sizeof(phy_mbus_c_dr100000_h1_config[0]), rxlpf_M2O_H1_filter }
};
MODIDX_CSR_CFG phy_mbus_r_4800_csrcfgs[] = {
    { MOD_IDX_0P5, phy_mbus_r_dr4800_h2p5_config, sizeof(phy_mbus_r_dr4800_h2p5_config)/sizeof(phy_mbus_r_dr4800_h2p5_config[0]), rxlpf_R_mode_S109 }
};
MODIDX_CSR_CFG phy_mbus_s_32768_csrcfgs[] = {
    { MOD_IDX_0P5, phy_mbus_s_dr32768_h3_config, sizeof(phy_mbus_s_dr32768_h3_config)/sizeof(phy_mbus_s_dr32768_h3_config[0]), rxlpf_O2M_H3_filter }
};
MODIDX_CSR_CFG phy_mbus_t_32768_csrcfgs[] = {
    { MOD_IDX_0P5, phy_mbus_t_dr32768_h3_config, sizeof(phy_mbus_t_dr32768_h3_config)/sizeof(phy_mbus_t_dr32768_h3_config[0]), rxlpf_O2M_H3_filter }
};
MODIDX_CSR_CFG phy_mbus_t_100000_csrcfgs[] = {
    { MOD_IDX_1, phy_mbus_t_dr100000_h1_config, sizeof(phy_mbus_t_dr100000_h1_config)/sizeof(phy_mbus_t_dr100000_h1_config[0]), rxlpf_M2O_H1_filter }
};

MODEM_CFG_GRP modem_config_group_normal[7] = {
    { 12500, phy_12500_csrcfgs, sizeof(phy_12500_csrcfgs)/sizeof(MODIDX_CSR_CFG) },
    { 50000, phy_50000_csrcfgs, sizeof(phy_50000_csrcfgs)/sizeof(MODIDX_CSR_CFG) },
    { 100000, phy_100000_csrcfgs, sizeof(phy_100000_csrcfgs)/sizeof(MODIDX_CSR_CFG) },
    { 125000, phy_125000_csrcfgs, sizeof(phy_125000_csrcfgs)/sizeof(MODIDX_CSR_CFG) },
    { 250000, phy_250000_csrcfgs, sizeof(phy_250000_csrcfgs)/sizeof(MODIDX_CSR_CFG) },
    { 500000, phy_500000_csrcfgs, sizeof(phy_500000_csrcfgs)/sizeof(MODIDX_CSR_CFG) },
    { 1000000, phy_1000000_csrcfgs, sizeof(phy_1000000_csrcfgs)/sizeof(MODIDX_CSR_CFG) }
};

MODEM_CFG_GRP_WMBUS modem_config_group_wmbus[6] = {
    { HAL_WMBUS_MODE_C, 50000, phy_mbus_c_50000_csrcfgs, sizeof(phy_mbus_c_50000_csrcfgs)/sizeof(MODIDX_CSR_CFG) },
    { HAL_WMBUS_MODE_C, 100000, phy_mbus_c_100000_csrcfgs, sizeof(phy_mbus_c_100000_csrcfgs)/sizeof(MODIDX_CSR_CFG) },
    { HAL_WMBUS_MODE_R, 4800, phy_mbus_r_4800_csrcfgs, sizeof(phy_mbus_r_4800_csrcfgs)/sizeof(MODIDX_CSR_CFG) },
    { HAL_WMBUS_MODE_S, 32768, phy_mbus_s_32768_csrcfgs, sizeof(phy_mbus_s_32768_csrcfgs)/sizeof(MODIDX_CSR_CFG) },
    { HAL_WMBUS_MODE_T, 32768, phy_mbus_t_32768_csrcfgs, sizeof(phy_mbus_t_32768_csrcfgs)/sizeof(MODIDX_CSR_CFG) },
    { HAL_WMBUS_MODE_T, 100000, phy_mbus_t_100000_csrcfgs, sizeof(phy_mbus_t_100000_csrcfgs)/sizeof(MODIDX_CSR_CFG) }
};
