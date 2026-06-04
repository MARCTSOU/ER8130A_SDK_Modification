/*
 * Copyright (C) 2025 Elite Semiconductor Microelectronics Technology Inc
 * All rights reserved.
 *
 */

#include "es_platform_components.h"
#if SHELL_EFUSE
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "wise_core.h"
#include "wise_efuse_api.h"
#include "wise_shell_v2/src/shell.h"

static int _efuseInitCmd(int argc, char **argv);
static int _readCmd(int argc, char **argv);
static int _writeCmd(int argc, char **argv);
static int _chipidCmd(int argc, char **argv);



static const shell_command_t efuse_subcmds[] = {
    SHELL_CMD(init, _efuseInitCmd, "init efuse system"), 
    SHELL_CMD(read, _readCmd, "read efuse address value"),
    SHELL_CMD(write, _writeCmd, "write efuse address value"),
    SHELL_CMD(id, _chipidCmd, "get efuse chip id"),
};

SHELL_CMD_GROUP_AUTO(efuse, efuse_subcmds, "efuse commands");


static int _efuseInitCmd(int argc, char **argv)
{
    wise_efuse_init();
    printf("The eFUSE system has been initialized\n");

    return 0;
}

static int _readCmd(int argc, char **argv)
{
    uint32_t addr;
    uint32_t byte_len = 0;
    uint32_t i;
    uint32_t addr_show;
    uint8_t *buf = NULL;

    if (argc < 3) {
        goto error;
    }

    addr = strtoul(argv[1], NULL, 16);
    byte_len = strtoul(argv[2], NULL, 16);

    buf = malloc(byte_len*sizeof(uint8_t));

    if (wise_efuse_read(addr, buf, byte_len) == WISE_SUCCESS) {
        for (i = 0; i< byte_len; i++) {
            addr_show = addr + (i);
            debug_print("r efuse [0x%lx] = 0x%02x\n", addr_show, buf[i]);
        }
    }
    free(buf);

    return 0;

error:
    printf("Usage: efuse read [addr(HEX)][byte length(HEX)]\n");
    return 0;
}

static int _writeCmd(int argc, char **argv)
{
    uint32_t addr;
    uint32_t val;
    uint32_t buf[2] = {0};

    if (argc < 3) {
        goto error;
    }

    addr = strtoul(argv[1], NULL, 16);
    val = strtoul(argv[2], NULL, 16);

    buf[0] = val;

    wise_efuse_write(addr, (uint8_t*)&buf[0], 4);
    wise_efuse_read(addr, (uint8_t*)&buf[1], 4);
    debug_print("w efuse [0x%lx] = 0x%08lx\n", addr, buf[1]);
    
    return 0;
    
error:
    printf("Usage: efuse write [addr(HEX)] [value(HEX)]\n");
    return 0;
}

static int _chipidCmd(int argc, char **argv)
{
    uint8_t i;
    uint8_t id_arr[8] = {0};
    
    wise_efuse_get_chip_unique(id_arr);
    
    for (i = 0; i< 8; i++) {
        debug_print("efuse chip id [0x%x] = 0x%02x\n", i, id_arr[i]);
    }

    return 0;
}

#endif /* SHELL_EFUSE */
