/*
 * Copyright (C) 2025 Elite Semiconductor Microelectronics Technology Inc
 * All rights reserved.
 *
 */

#include "es_platform_components.h"
#if SHELL_WDT
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "wise_shell_v2/src/shell.h"
#include "api/wise_wdt_api.h"

static int _wdtInitCmd(int argc, char **argv);
static int _deinitCmd(int argc, char **argv);
static int _configCmd(int argc, char **argv);
static int _startCmd(int argc, char **argv);
static int _stopCmd(int argc, char **argv);
static int _setTimeoutCmd(int argc, char **argv);
static int _refreshCmd(int argc, char **argv);
static int _periodCmd(int argc, char **argv);
static int _statusCmd(int argc, char **argv);
static int _demoCmd(int argc, char **argv);
static int _cdmsCmd(int argc, char **argv);

static const shell_command_t wdt_subcmds[] = {
    SHELL_CMD(init, _wdtInitCmd, "Initialize WDT"),
    SHELL_CMD(deinit, _deinitCmd, "Deinitialize WDT"),
    SHELL_CMD(config, _configCmd, "Config WDT [reset_en] [ms]"),
    SHELL_CMD(start, _startCmd, "Start WDT"),
    SHELL_CMD(stop, _stopCmd, "Stop WDT"),
    SHELL_CMD(settimeout, _setTimeoutCmd, "Set WDT timeout [ms]"),
    SHELL_CMD(refresh, _refreshCmd, "Refresh (kick) WDT"),
    SHELL_CMD(period, _periodCmd, "Get WDT period"),
    SHELL_CMD(cdms, _cdmsCmd, "Get WDT countdown ms"),
    SHELL_CMD(status, _statusCmd, "Get WDT status"),
    SHELL_CMD(demo, _demoCmd, "WDT demo function"),
};

SHELL_CMD_GROUP_AUTO(wdt, wdt_subcmds, "WDT commands");

void my_wdt_callback(void *context, uint8_t idx)
{
    printf("WDT event triggered!\n");
    wise_wdt_set_refresh();
    printf("WDT refresh\n");
}

static int _wdtInitCmd(int argc, char **argv)
{
    if (wise_wdt_init() == WISE_SUCCESS) {
        printf("WDT initialized successfully.\n");
    } else {
        printf("Failed to initialize WDT.\n");
    }
    return 0;
}

static int _deinitCmd(int argc, char **argv)
{
    if (wise_wdt_deinit() == WISE_SUCCESS) {
        printf("WDT deinitialized successfully.\n");
    } else {
        printf("Failed to deinitialize WDT.\n");
    }
    return 0;
}

static int _configCmd(int argc, char **argv)
{
    if (argc < 3) {
        printf("Usage: wdt config [reset_en] [timeout_ms]\n");
        return 0;
    }

    uint32_t reset_en   = (uint32_t)strtoul(argv[1], NULL, 10);
    uint32_t timeout_ms = (uint32_t)strtoul(argv[2], NULL, 10);

    wise_wdt_config(reset_en, timeout_ms);
    printf("WDT configured: reset_en=%lu, timeout_ms=%lu.\n", reset_en, timeout_ms);

    // e.g., wise_wdt_register_callback(WDT_EVENT_TIMEOUT, my_wdt_callback,
    // NULL);

    return 0;
}

static int _startCmd(int argc, char **argv)
{
    wise_wdt_start();
    printf("WDT started.\n");
    return 0;
}

static int _stopCmd(int argc, char **argv)
{
    wise_wdt_stop();
    printf("WDT stopped.\n");
    return 0;
}

static int _setTimeoutCmd(int argc, char **argv)
{
    if (argc < 2) {
        printf("Usage: wdt settimeout [timeout_ms]\n");
        return 0;
    }

    uint32_t timeout_ms = (uint32_t)strtoul(argv[1], NULL, 10);
    wise_wdt_set_timeout(timeout_ms);
    printf("WDT timeout set to %lu ms.\n", timeout_ms);
    return 0;
}

static int _refreshCmd(int argc, char **argv)
{
    wise_wdt_set_refresh();
    printf("WDT refreshed (kicked).\n");
    return 0;
}

static int _periodCmd(int argc, char **argv)
{
    uint32_t period = wise_wdt_get_period();
    printf("WDT period: %lu \n", period);
    return 0;
}

static int _cdmsCmd(int argc, char **argv)
{
    uint32_t period  = wise_wdt_get_period();
    uint64_t tmp     = (uint64_t)period * 1000ULL;
    tmp             /= SystemCoreClock;
    if (tmp > 0xFFFFFFFFUL) {
        tmp = 0xFFFFFFFFUL;
    }
    printf("WDT countdown ms: %lu\n", (uint32_t)tmp);
    return 0;
}

static int _statusCmd(int argc, char **argv)
{
    uint32_t status = wise_wdt_get_status();
    printf("WDT status: 0x%08lX\n", status);
    return 0;
}

static int _demoCmd(int argc, char **argv)
{
    printf("Running WDT demo...\n");

    if (wise_wdt_init() == WISE_SUCCESS) {
        printf("WDT initialized.\n");
    } else {
        printf("WDT initialization failed.\n");
        return 0;
    }

    uint32_t demo_timeout_ms = 10000;
    wise_wdt_set_timeout(demo_timeout_ms);
    printf("WDT timeout set to %lu ms.\n", demo_timeout_ms);

    wise_wdt_config(1, demo_timeout_ms);

    if (wise_wdt_register_callback(WDT_EVENT_TIMEOUT, my_wdt_callback, NULL) == WISE_SUCCESS) {
        printf("WDT callback registered.\n");
    }

    wise_wdt_start();
    printf("WDT started. Please observe system behavior or type 'wdt refresh' "
           "to kick.\n");
    printf("Type 'wdt status' or 'wdt period' to see info.\n");
    printf("Type 'wdt refresh' to prevent reset.\n");
    printf("Type 'wdt stop' to stop WDT.\n");

    return 0;
}
#endif /* SHELL_WDT */
