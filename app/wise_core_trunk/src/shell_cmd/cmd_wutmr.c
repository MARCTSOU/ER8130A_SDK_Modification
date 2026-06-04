#include "es_platform_components.h"
#if SHELL_WUTMR
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "wise_core.h"
#include "wise_sys_api.h"
#include "wise_wutmr_api.h"
#include "wise_gpio_api.h"
#include "wise_shell_v2/src/shell.h"

static int _wutmrInfoCmd(int argc, char **argv);
static int _wutmrGetCounterCmd(int argc, char **argv);
static int _wutmrSWCalCmd(int argc, char **argv);
static int _wutmrGPIOMeasureCmd(int argc, char **argv);

static const shell_command_t wutmr_subcmds[] = {
    SHELL_CMD(info, _wutmrInfoCmd, "Display WUTMR info"),
    SHELL_CMD(counter, _wutmrGetCounterCmd, "Get current WUTMR counter"),
    SHELL_CMD(cal, _wutmrSWCalCmd, "Do WUTMR SW calibration"),
    SHELL_CMD(measure, _wutmrGPIOMeasureCmd, "Toggle GPIO for measurement"),
};

SHELL_CMD_GROUP_AUTO(wutmr, wutmr_subcmds, "WUTMR commands");

static int _wutmrInfoCmd(int argc, char **argv)
{
    printf("WUTMR clock source: ");
    if(ES_DEVICE_LFOSC_SELECT == SYS_LFOSC_CLK_DISABLE)
        printf("disabled\n");
    if(ES_DEVICE_LFOSC_SELECT == SYS_LFOSC_CLK_SRC_INTERNAL_32K)
        printf("internal OSC 32K\n");
    if(ES_DEVICE_LFOSC_SELECT == SYS_LFOSC_CLK_SRC_INTERNAL_16K)
        printf("internal OSC 16K\n");
    if(ES_DEVICE_LFOSC_SELECT == SYS_LFOSC_CLK_SRC_EXTERNAL_32K)
        printf("external crystal 32K\n");
        
    return 0;
}

static int _wutmrGetCounterCmd(int argc, char **argv)
{
    printf("WUTMR Counter = %08x\n", (unsigned int)wise_wutmr_get_counter());
    return 0;
}

static int _wutmrSWCalCmd(int argc, char **argv)
{
    uint32_t calPeriodMs = 0;
    uint32_t calResult = 0;
    
    if(argc != 2)
        goto help;

    calPeriodMs = strtoul(argv[1], NULL, 10);

    if(calPeriodMs > 0)
    {
        printf("Start WUTMR calibration\n");

        calResult = wise_wutmr_clk_calibrate(calPeriodMs);
        printf("Result: %lu per second\n", calResult);
    }
    else
    {
        printf("Invalid time period\n");
        goto help;
    }

    return 0;
    
help:
    printf("Invalid parameters.\n");
    printf("Usage: wutmr cal [period_ms]\n");
    return 0;
}

static void doWutmrMeasurement(uint8_t ipPin, uint32_t timeSec)
{
    WISE_GPIO_CFG_T testIoCfg = {0};
    uint32_t startTime = 0;
    uint32_t timeLapsed = 0;

    printf("Start WUTMR measurement for %lu seconds.\n", (unsigned long)timeSec);
    
    testIoCfg.pin_idx = ipPin;
    testIoCfg.mode = MODE_GPIO;
    testIoCfg.direction = GPIO_DIR_OUTPUT;
    testIoCfg.int_en = GPIO_INT_DISABLE;
    testIoCfg.int_type = GPIO_INT_DISABLE;

    wise_gpio_cfg(&testIoCfg);
    wise_gpio_write(ipPin, GPIO_LOW);

    startTime = wise_wutmr_get_counter();
    while(1)
    {
        uint32_t now = wise_wutmr_get_counter();

        if((now - startTime) >= wise_wutmr_ms_to_clk(1000))
        {
            wise_gpio_toggle(ipPin);
            
            startTime = now;
            timeLapsed++;
            if(timeLapsed >= timeSec)
                break;
        }
    }

    printf("Finished WUTMR measurement with GPIO.\n");
}

static int _wutmrGPIOMeasureCmd(int argc, char **argv)
{
    uint8_t ioPin = 0xff;
    uint32_t testPeriod = 0;
    
    if(argc != 3)
        goto help;

    ioPin = strtoul(argv[1], NULL, 10);
    testPeriod = strtoul(argv[2], NULL, 10);

    if(ioPin >= 16)
    {
        printf("Invalid GPIO pin\n");
        return 0;
    }

    if(testPeriod == 0)
    {
        printf("Invalid timer period\n");
        return 0;
    }

    doWutmrMeasurement(ioPin, testPeriod);
    
    return 0;

help:
    printf("Invalid parameters.\n");
    printf("Usage: wutmr measure [GPIO_PIN] [period in seconds]\n");
    return 0;
}

#endif

