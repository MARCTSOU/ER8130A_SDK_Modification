/*
 * Copyright (C) 2025 Elite Semiconductor Microelectronics Technology Inc
 * All rights reserved.
 *
 */

#include "es_platform_components.h"
#if SHELL_NFC
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "wise_core.h"
#include "api/wise_nfc_api.h"

#include "wise_shell_v2/src/shell.h"

static int _nfcInitCmd(int argc, char **argv);
static int _txpwrCmd(int argc, char **argv);
static int _confCmd(int argc, char **argv);
static int _workCmd(int argc, char **argv);
static int _lockCmd(int argc, char **argv);
static int _dpeCmd(int argc, char **argv);
static int _blkCmd(int argc, char **argv);
static int _hostCmd(int argc, char **argv);
static int _intCmd(int argc, char **argv);
static int _pwsrcCmd(int argc, char **argv);
static int _wkupCmd(int argc, char **argv);

static const shell_command_t nfc_subcmds[] = {
    SHELL_CMD(init, _nfcInitCmd, "init nfc system"), 
    SHELL_CMD(conf, _confCmd, "nfc configure"),
    SHELL_CMD(txpwr, _txpwrCmd, "nfc tx power"),     
    SHELL_CMD(work, _workCmd, "nfc work mode"),
    SHELL_CMD(lock, _lockCmd, "nfc lock mode"),      
    SHELL_CMD(dpe, _dpeCmd, "nfc dpe control"),
    SHELL_CMD(blk, _blkCmd, "nfc block read/write"), 
    SHELL_CMD(host, _hostCmd, "nfc host (lock/unlock)"),
    SHELL_CMD(int, _intCmd, "nfc int (int_idx)"),    
    SHELL_CMD(pwsrc, _pwsrcCmd, "nfc pwrsrc (src)"), 
    SHELL_CMD(wkup, _wkupCmd, "nfc wakeup from mode (sleep/shutdowm)"),
};

SHELL_CMD_GROUP_AUTO(nfc, nfc_subcmds, "NFC commands");

void _my_nfc_callback(void *context, uint8_t idx)
{
    printf("%s : NFC event triggered! idx = %d \n", __func__, idx);
}

static int _nfcInitCmd(int argc, char **argv)
{
    uint8_t initMode = 1;

    WISE_NFC_CFG_T nfc_cfg = {
        .work_mode = 1, //0 = default, 1 = full mode
        .lock_mode = 1, //0 = mode 1, 1 = mode 2
        .int_idx   = NFC_INT_IDX_1,
    };

    uint32_t tag_cnt[] = {
        0xC8743400,
        0x801CE3E1,
        0x0000009E,
        0x001210E1,
        0x65025419,
        0x2069486E,
        0x49202E2E,
        0x206D6120,
        0x79687053,
        0x7420786E,
        0xFE363063,
        0x00000000,
        0x00000000,
    };

    if (argc == 2) {
        initMode = (strtoul(argv[1], NULL, 10) & 0x01);

        if (initMode == 0) {
            wise_nfc_init();
            wise_nfc_config(&nfc_cfg);
            wise_nfc_block_write_data(0, 14, tag_cnt);
            wise_nfc_register_int_callback(NFC_INT_IDX_0, _my_nfc_callback, NULL);
            wise_nfc_register_int_callback(NFC_INT_IDX_1, _my_nfc_callback, NULL);

            printf("nfc init [%d] done\n", initMode);
        }
    }

    // handle unexpect input behavior
    if (argc == 1 || argc > 2) {
        debug_print("input error!\n");
        debug_print("Usage:init [0/1]\n");
        debug_print("[0]:normal\n");
        debug_print("[1]:TBD\n");
    }

    return 0;
}

static void _nfc_show_info(void)
{
    debug_print("work_mode: %d (0 = default, 1 = full mode)\n", wise_nfc_get_mem_work_mode());
    debug_print("lock_mode: %d (0 = mode 1, 1 = mode 2)\n", wise_nfc_get_mem_lock_mode());
    debug_print("interupt idx: %d\n", wise_nfc_get_interrupt_idx());
}

static int _confCmd(int argc, char **argv)
{
    if (argc == 1) {
        _nfc_show_info();
    } else {
        debug_print("input error!\n");
        debug_print("Usage:rf conf\n");
    }

    return 0;
}

static int _txpwrCmd(int argc, char **argv)
{
#if 0
    uint8_t inputPwr;
    uint8_t Pwr;

    if (argc == 2) {
        //Pwr = radioGetTxPwr();
        debug_print("Current tx power %d\n", Pwr);
        return 0;
    }

    if (argc == 3) {
        if (isRadioConfigured() == 0) {
            debug_print("Please exec rf init first!!\n");
            return 0;
        }

        inputPwr = strtoul(argv[2], NULL, 10);

        if (isInputPwrVaild(inputPwr)) {
            radioSetTxPwr(inputPwr);
            Pwr = radioGetTxPwr();
            debug_print("Set tx power %d\n", Pwr);
        } else {
            debug_print("Tx power range (0-%d).\n", MAX_TX_PWR_LEVEL);
        }

        return 0;
    }

    debug_print("input error!\n");
#endif
    return 0;
}

static int _workCmd(int argc, char **argv)
{
    uint8_t work_mode = 0;

    if (argc == 1) {
        work_mode = wise_nfc_get_mem_work_mode();

        debug_print("mem work mode = %d (0=defaul/ 1=full)\n", work_mode);
    }

    if (argc == 2) {
        work_mode = strtoul(argv[1], NULL, 10);

        wise_nfc_set_mem_work_mode(work_mode);

        debug_print("set work mode = %d(0=defaul/ 1=full)\n", work_mode);
    }

    if (argc != 1 && argc != 2) {
        debug_print("input error!\n");
        debug_print("Usage:nfc work [0/1] \n");
    }

    return 0;
}

static int _lockCmd(int argc, char **argv)
{
    uint8_t lock_mode = 0;

    if (argc == 1) {
        lock_mode = wise_nfc_get_mem_lock_mode();

        debug_print("mem lock mode = %d (0=mode1/ 1=mode2) \n", lock_mode);
    }

    if (argc == 2) {
        lock_mode = strtoul(argv[1], NULL, 10);

        wise_nfc_set_mem_lock_mode(lock_mode);

        debug_print("set lock mode = %d (0=mode1/ 1=mode2) \n", lock_mode);
    }

    if (argc != 1 && argc != 2) {
        debug_print("input error!\n");
        debug_print("Usage:nfc lock [0/1]\n");
    }

    return 0;
}

static int _dpeCmd(int argc, char **argv)
{
    if (argc == 1) {
        debug_print("dpe status info = 0x%x\n", wise_nfc_get_dpe_status_info());
        debug_print("dpe ctrl info = 0x%x\n", wise_nfc_get_dpe_ctrl_info());
    }

    if (argc == 2) {}

    if (argc != 1 && argc != 2) {
        debug_print("input error!\n");
        debug_print("Usage:nfc dpe \n");
    }

    return 0;
}

static int _blkCmd(int argc, char **argv)
{
    uint32_t block_idx;
    uint32_t rx_data_buff;
    uint32_t tx_data_buff;

    if (argc == 2) {
        block_idx = strtoul(argv[1], NULL, 16);

        wise_nfc_block_read_data(block_idx, 1, &rx_data_buff);

        debug_print("r block[0x%lx] = 0x%08lx\n", block_idx, rx_data_buff);
    }

    if (argc == 3) {
        block_idx    = strtoul(argv[1], NULL, 16);
        tx_data_buff = strtoul(argv[2], NULL, 16);

        wise_nfc_block_write_data(block_idx, 1, &tx_data_buff);

        wise_nfc_block_read_data(block_idx, 1, &rx_data_buff);

        debug_print("w block[0x%lx] = 0x%08lx => 0x%08lx\n", block_idx, tx_data_buff, rx_data_buff);
    }

    if (argc != 2 && argc != 3) {
        debug_print("input error!\n");
        debug_print("Usage:nfc block [block num(HEX)] [block write data(HEX)]\n");
    }

    return 0;
}

static int _hostCmd(int argc, char **argv)
{
    uint8_t lock = 0;

    if (argc == 2) {
        lock = strtoul(argv[1], NULL, 10);

        wise_nfc_set_host_locked(lock);

        debug_print("set host lock = %d ( 1=locked/ 0=unlocked) \n", lock);
    }

    if (argc != 2) {
        debug_print("input error!\n");
        debug_print("Usage:nfc host [1=locked/ 0=unlocked]\n");
    }

    return 0;
}

static int _intCmd(int argc, char **argv)
{
    uint8_t int_idx = 0;

    if (argc == 1) {
        int_idx = wise_nfc_get_interrupt_idx();

        debug_print("host int index = %d \n", int_idx);
    }

    if (argc == 2) {
        int_idx = strtoul(argv[1], NULL, 10);

        wise_nfc_set_interrupt_idx(int_idx);

        debug_print("set host int index = %d \n", int_idx);
    }

    if (argc != 1 && argc != 2) {
        debug_print("input error!\n");
        debug_print("Usage:nfc int [int_idx(0/1)]\n");
    }

    return 0;
}

static int _pwsrcCmd(int argc, char **argv)
{
    uint8_t pwr_src = 0;

    if (argc == 1) {
        pwr_src = (uint8_t)wise_nfc_get_pwr_src();

        debug_print("current nfc power src = %d (0=mcu/ 1=reader)\n", pwr_src);
    }

    if (argc == 2) {
        pwr_src = strtoul(argv[1], NULL, 10);

        if (pwr_src >= 2) {
            debug_print("power source is bad = %d\n", pwr_src);
            return 0;
        }

        wise_nfc_switch_pwr_src((NFC_PWR_MODE_T)pwr_src);

        debug_print("switch power src = %d (0=mcu/ 1=reader) \n", pwr_src);
    }

    if (argc != 1 && argc != 2) {
        debug_print("input error!\n");
        debug_print("Usage:nfc pwrsrc [0=mcu/ 1=reader]\n");
    }

    return 0;
}

static int _wkupCmd(int argc, char **argv)
{
    uint8_t pwr_mode = 0;
    uint8_t mode;

    if (argc == 2) {
        mode = strtoul(argv[1], NULL, 10);

        if (mode >= 2) {
            debug_print("sleep mode is bad = %d\n", mode);
            return 0;
        }

        if (mode == 1) {
            pwr_mode = PWR_MODE_SLEEP;
        }
        if (mode == 2) {
            pwr_mode = PWR_MODE_SHUTDOWN;
        }

        wise_nfc_set_wakeup_config(pwr_mode);

        debug_print("set wakeup by NFC from mode :[%d] (1=sleep/ 2=shutdown) \n", mode);
    }

    if (argc != 2) {
        debug_print("input error!\n");
        debug_print("Usage:nfc wkup [1=sleep/ 2=shutdown]\n");
    }

    return 0;
}

#endif /* SHELL_NFC */
