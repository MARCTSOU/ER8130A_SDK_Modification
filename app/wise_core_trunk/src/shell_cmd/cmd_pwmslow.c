/*
 * Copyright (C) 2025 Elite Semiconductor Microelectronics Technology Inc
 * All rights reserved.
 *
 */

#include "es_platform_components.h"
#if SHELL_PWMSLOW
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "wise_shell_v2/src/shell.h"
#include "api/wise_pwmslow_api.h"

static int _pwmslowInitCmd(int argc, char **argv);
static int _deinitCmd(int argc, char **argv);
static int _configPeriodCmd(int argc, char **argv);
static int _configFrequencyCmd(int argc, char **argv);
static int _startCmd(int argc, char **argv);
static int _stopCmd(int argc, char **argv);
static int _demoCmd(int argc, char **argv);
static void my_pwmslow_callback(void *context, uint8_t pwm_idx);

static const shell_command_t pwmslow_subcmds[] = {
    SHELL_CMD(init, _pwmslowInitCmd, "Initialize PWMSLOW"),
    SHELL_CMD(deinit, _deinitCmd, "Deinitialize PWMSLOW"),
    SHELL_CMD(cfgp, _configPeriodCmd, "Configure PWMSLOW with period control"),
    SHELL_CMD(cfgf, _configFrequencyCmd, "Configure PWMSLOW with frequency control"),
    SHELL_CMD(start, _startCmd, "Start PWMSLOW"),
    SHELL_CMD(stop, _stopCmd, "Stop PWMSLOW"),
    SHELL_CMD(demo, _demoCmd, "PWMSLOW demo function"),
};

SHELL_CMD_GROUP_AUTO(pwmslow, pwmslow_subcmds, "PWMSLOW commands");

static void my_pwmslow_callback(void *context, uint8_t pwm_idx)
{
    printf("PWMSLOW interrupt triggered! Context: %p\n", context);
}

static int _pwmslowInitCmd(int argc, char **argv)
{
    if (wise_pwmslow_init() == WISE_SUCCESS) {
        printf("PWMSLOW initialized successfully\n");
    } else {
        printf("PWMSLOW initialization failed\n");
    }
    return 0;
}

static int _deinitCmd(int argc, char **argv)
{
    if (wise_pwmslow_deinit() == WISE_SUCCESS) {
        printf("PWMSLOW deinitialized successfully\n");
    } else {
        printf("PWMSLOW deinitialization failed\n");
    }
    return 0;
}

static int _configPeriodCmd(int argc, char **argv)
{
    if (argc < 7) {
        printf("Usage: pwmslow config_period <gpio_index> <period> "
               "<active_period> <center_align_en> <oneshot_en> <oneshot_num>\n");
        return 0;
    }

    uint8_t gpio_index = atoi(argv[1]);
    WISE_PWMSLOW_CONF_T pwmslow_conf;
    memset(&pwmslow_conf, 0, sizeof(pwmslow_conf));

    pwmslow_conf.common.mode            = PWMSLOW_MODE_PERIOD;
    pwmslow_conf.u.period.period        = atoi(argv[2]);
    pwmslow_conf.u.period.active_period = atoi(argv[3]);
    pwmslow_conf.common.center_align_en = atoi(argv[4]);
    pwmslow_conf.common.oneshot_en      = atoi(argv[5]);
    pwmslow_conf.common.oneshot_num     = atoi(argv[6]);

    if (wise_pwmslow_configure(gpio_index, &pwmslow_conf) == WISE_SUCCESS) {
        printf("PWMSLOW configured successfully with period control.\n");
        if (pwmslow_conf.common.oneshot_en == ENABLE) {
            wise_pwmslow_register_callback(0, my_pwmslow_callback, NULL);
            printf("PWMSLOW interrupt enabled and callback registered.\n");
        }
    } else {
        printf("PWMSLOW configuration failed.\n");
    }
    return 0;
}

static int _configFrequencyCmd(int argc, char **argv)
{
    if (argc < 8) {
        printf("Usage: pwmslow config_frequency <gpio_index> <frequency_Hz> "
               "<duty_percent> <idle_status> <low_active_en> <oneshot_en> "
               "<oneshot_num>\n");
        return 0;
    }

    uint8_t gpio_index = atoi(argv[1]);
    WISE_PWMSLOW_CONF_T pwmslow_conf;
    memset(&pwmslow_conf, 0, sizeof(pwmslow_conf));

    pwmslow_conf.common.mode          = PWMSLOW_MODE_FREQUENCY;
    pwmslow_conf.u.freq.frequency_Hz  = atoi(argv[2]);
    pwmslow_conf.u.freq.duty_percent  = atoi(argv[3]);
    pwmslow_conf.common.idle_status   = atoi(argv[4]);
    pwmslow_conf.common.low_active_en = atoi(argv[5]);
    pwmslow_conf.common.oneshot_en    = atoi(argv[6]);
    pwmslow_conf.common.oneshot_num   = atoi(argv[7]);

    if (wise_pwmslow_configure(gpio_index, &pwmslow_conf) == WISE_SUCCESS) {
        printf("PWMSLOW configured successfully with frequency control.\n");
        if (pwmslow_conf.common.oneshot_en == ENABLE) {
            wise_pwmslow_register_callback(PWMSLOW_EVENT_TRIGGER, my_pwmslow_callback, NULL);
            printf("PWMSLOW interrupt enabled and callback registered.\n");
        }
    } else {
        printf("PWMSLOW configuration failed.\n");
    }
    return 0;
}

static int _startCmd(int argc, char **argv)
{
    if (argc != 1) {
        printf("Usage: pwmslow start \n");
        return 0;
    }
    wise_pwmslow_start();
    printf("PWMSLOW started \n");
    return 0;
}

static int _stopCmd(int argc, char **argv)
{
    if (argc != 1) {
        printf("Usage: pwmslow stop \n");
        return 0;
    }
    wise_pwmslow_stop();
    printf("PWMSLOW stopped \n");
    return 0;
}

static int _demoCmd(int argc, char **argv)
{
    if (argc != 2) {
        printf("Usage: pwmslow demo <gpio_index>\n");
        return 0;
    }

    printf("Running PWMSLOW demo...\n");
    uint8_t gpio_pin = atoi(argv[1]);
    if (wise_pwmslow_init() == WISE_SUCCESS) {
        printf("PWMSLOW initialized\n");
    } else {
        printf("PWMSLOW initialization failed\n");
        return 0;
    }

    WISE_PWMSLOW_CONF_T pwmslow_conf = {
        .common.mode            = PWMSLOW_MODE_FREQUENCY,
        .u.freq.frequency_Hz    = 10,
        .u.freq.duty_percent    = 25,
        .common.center_align_en = DISABLE,
        .common.oneshot_en      = ENABLE,
        .common.oneshot_num     = 10,
    };

    if (wise_pwmslow_configure(gpio_pin, &pwmslow_conf) == WISE_SUCCESS) {
        printf("PWMSLOW configured with frequency %ldHz frequency duty percent "
               "%ld and interrupt enabled\n",
               pwmslow_conf.u.freq.frequency_Hz, pwmslow_conf.u.freq.duty_percent);
        wise_pwmslow_register_callback(PWMSLOW_EVENT_TRIGGER, my_pwmslow_callback, NULL);
    } else {
        printf("Failed to configure PWMSLOW channel\n");
        return 0;
    }
    printf("PWMSLOW started on gpio%d \n", gpio_pin);
    wise_pwmslow_start();

    return 0;
}
#endif /* SHELL_PWMSLOW */
