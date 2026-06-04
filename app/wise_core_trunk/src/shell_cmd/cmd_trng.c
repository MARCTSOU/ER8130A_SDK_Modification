/*
 * Copyright (C) 2025 Elite Semiconductor Microelectronics Technology Inc
 * All rights reserved.
 *
 */

#include "es_platform_components.h"
#if SHELL_TRNG
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "wise_shell_v2/src/shell.h"
#include "api/wise_trng_api.h"

uint8_t trngInited = 0;

static int _trngInitCmd(int argc, char **argv);
static int _trngGenCmd(int argc, char **argv);

static const shell_command_t trng_subcmds[] = {
    SHELL_CMD(init, _trngInitCmd, "TRNG init function"),
    SHELL_CMD(gen, _trngGenCmd, "TRNG generate function"),
};

SHELL_CMD_GROUP_AUTO(trng, trng_subcmds, "TRNG commands");

static int _trngInitCmd(int argc, char **argv)
{
    if (argc != 1) {
        goto invalid;
    }

    if (trngInited == 0) {
        wise_trng_init();
        wise_trng_enable();
        trngInited = 1;

        printf("TRNG inited.\n");
    } else {
        printf("TRNG already inited\n");
    }

    return 0;

invalid:
    printf("usage : trng init\n");
    return 0;
}

static int _trngGenCmd(int argc, char **argv)
{
#define TRNG_TMP_BUF_LEN 64
#define OUTPUT_ARRAY_FORMAT
    int genLen      = 0;
    uint8_t *tmpBuf = NULL;
    if (argc != 2) {
        goto invalid;
    }

    genLen = strtoul(argv[1], NULL, 10);
    if (genLen >= 0) {
        int segLen = 0;
        int i;

        tmpBuf = malloc(TRNG_TMP_BUF_LEN);

#ifdef OUTPUT_ARRAY_FORMAT
        printf("unsigned char trngData[] = {\n");
#endif

        while (genLen > 0) {
            if (genLen >= TRNG_TMP_BUF_LEN) {
                segLen = TRNG_TMP_BUF_LEN;
            } else {
                segLen = genLen;
            }

            memset(tmpBuf, 0, TRNG_TMP_BUF_LEN);

            wise_trng_generate(tmpBuf, segLen);
            for (i = 0; i < segLen; i++) {
#ifdef OUTPUT_ARRAY_FORMAT
                printf("0x%02X, ", tmpBuf[i]);
                if ((i & 0xf) == 0xf) {
                    printf("\n");
                }
#else
                printf("%02X", tmpBuf[i]);
                if ((i & 0x1f) == 0x1f) {
                    printf("\n");
                }
#endif
            }

            genLen -= segLen;
        }

        printf("\n");

#ifdef OUTPUT_ARRAY_FORMAT
        printf("};\n");
#endif

        free(tmpBuf);
    } else {
        goto invalid;
    }

    return 0;

invalid:
    printf("usage : trng gen [num_bytes]\n");
    return 0;
}

#endif /* SHELL_TRNG */
