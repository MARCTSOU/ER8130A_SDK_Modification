/*
 * Copyright (C) 2025 Elite Semiconductor Microelectronics Technology Inc
 * All rights reserved.
 *
 */

#include "es_platform_components.h"
#include "wise.h"

#include "wise_core.h"
#include "wise_sys_api.h"
#include "wise_flash_api.h"

#if MIDDLEWARE_RETARGET
#include "retarget/retarget.h"
#endif
#if MIDDLEWARE_WISE_SHELL
#include "wise_shell/shell.h"
#endif

#include "util_debug_log.h"

static void _show_warm_reset_info(void)
{
    static const struct {
        uint32_t    flag;
        const char *name;
    } reset_reasons[] = {
        { RESET_INFO_SYS_REQ,     "WARM RESET: [SYS RESET]\n"    },
        { RESET_INFO_WDOG_RST,    "WARM RESET: [WATCH DOG]\n"    },
        { RESET_INFO_LOCKUP_RST,  "WARM RESET: [LOCKUP RESET]\n" },
        { RESET_INFO_BOD_RST,     "WARM RESET: [BOD RESET]\n"    },
        { RESET_INFO_CHIP_RST,    "WARM RESET: [CHIP RESET]\n"   },
        { RESET_INFO_EXT_PMU_RST, "WARM RESET: [EXT PMU]\n"      },
    };

    uint32_t reset_info = wise_sys_get_warm_reset_info();
    wise_sys_clear_warm_reset_info();

    if (!reset_info)
        return;

    for (int i = 0; i < (int)(sizeof(reset_reasons) / sizeof(reset_reasons[0])); i++) {
        if (reset_info & reset_reasons[i].flag)
            debug_print("%s", reset_reasons[i].name);
    }
}

void print_info()
{
    uint8_t uidBuf[32];
    uint8_t uidLen = 32;
    int i;
    WISE_SDK_VERSION_T sdkVersion;
    
    if(WISE_SUCCESS != wise_flash_get_uid(uidBuf, &uidLen))
        uidLen = 0;

    wise_core_get_version(&sdkVersion);

    printf("\n");
    printf("\n");
    printf("========================================\n");
    printf("WISE_CORE_V2 DEVELOPMENT   V0.00\n");
    printf("Built@ %s %s\n", __DATE__, __TIME__);
    printf("Platform: %s CHIP_ID=%08lx\n", CHIP_SOC_UNIQUE, wise_sys_get_chip_id());
    if(uidLen)
    {
        printf("Flash UID: ");
        for(i = 0; i < uidLen; i++)
            printf("%02x", uidBuf[i]);
        printf("\n");
    }
    printf("SDK Version: %d.%04d %08X\n", sdkVersion.verMajor, sdkVersion.verMinor, (unsigned int)sdkVersion.signature);
#ifdef ES_BOARD_NAME
        printf("Board: %s\n", ES_BOARD_NAME);
#endif
    printf("========================================\n");

    _show_warm_reset_info();    

    fflush(stdout);
}

int main(void)
{
    if (WISE_SUCCESS != wise_init()) 
    {
        while (1);
    }
    
    print_info();

    util_log_enable(true);
    
    while (1) 
    {
        wise_main_proc();
    }
    
    return 0;
}
