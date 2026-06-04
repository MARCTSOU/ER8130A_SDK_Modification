/*
 * Copyright (C) 2025 Elite Semiconductor Microelectronics Technology Inc
 * All rights reserved.
 *
 */

#include "es_platform_components.h"
#if SHELL_GPIO
#include "api/wise_tick_api.h"
#include "api/wise_gpio_api.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "wise_shell_v2/src/shell.h"

static int _gpioInitCmd(int argc, char **argv);
static int _deinitCmd(int argc, char **argv);
static int _configCmd(int argc, char **argv);
static int _readCmd(int argc, char **argv);
static int _writeCmd(int argc, char **argv);
static int _toggleCmd(int argc, char **argv);
static int _demoCmd(int argc, char **argv);
static int _dirCmd(int argc, char **argv);
static int _debugCmd(int argc, char **argv);
static int _testCmd(int argc, char **argv);
static int _gioCmd(int argc, char **argv);




static const shell_command_t gpio_subcmds[] = {
    SHELL_CMD(init, _gpioInitCmd, "Initialize GPIO"),
    SHELL_CMD(deinit, _deinitCmd, "Deinitialize GPIO"),
    SHELL_CMD(dir, _dirCmd, "GPIO Direction status"),
    SHELL_CMD(config, _configCmd, "Configure GPIO"),
    SHELL_CMD(read, _readCmd, "Read GPIO status"),
    SHELL_CMD(write, _writeCmd, "Write GPIO status"),
    SHELL_CMD(toggle, _toggleCmd, "Toggle GPIO state"),
    SHELL_CMD(demo, _demoCmd, "GPIO demo function"),
    SHELL_CMD(dbg, _debugCmd, "GPIO debug bus function"),
    SHELL_CMD(gio, _gioCmd, "GPIO GIO mode"),
    SHELL_CMD(test, _testCmd, "GPIO output test"),
};

SHELL_CMD_GROUP_AUTO(gpio, gpio_subcmds, "GPIO commands");

static int _gpioInitCmd(int argc, char **argv)
{
    wise_gpio_init();
    printf("GPIO initialized successfully\n");
    return 0;
}

static int _deinitCmd(int argc, char **argv)
{
    wise_gpio_deinit();
    printf("GPIO deinitialized successfully\n");
    return 0;
}

static int _dirCmd(int argc, char **argv)
{
    if (argc < 2) {
        printf("Usage: gpio dir <pin_idx>\n");
        return 0;
    }

    uint8_t pin_idx          = atoi(argv[1]);
    GPIO_DIRECTION direction = wise_gpio_get_direction(pin_idx);
    printf("GPIO %d direction: %s\n", pin_idx,
           direction == GPIO_DIR_OUTPUT ? "OUTPUT" : "INPUT");
    return 0;
}

static int _configCmd(int argc, char **argv)
{
    if (argc < 6) {
        printf("Usage: gpio config <pin_idx> <mode> <direction> <int_en> "
               "<int_type>\n");
        return 0;
    }

    WISE_GPIO_CFG_T gpio_cfg;
    memset(&gpio_cfg, 0, sizeof(gpio_cfg));

    gpio_cfg.pin_idx   = atoi(argv[1]);
    gpio_cfg.mode      = atoi(argv[2]);
    gpio_cfg.direction = atoi(argv[3]);
    gpio_cfg.int_en    = atoi(argv[4]);
    gpio_cfg.int_type  = atoi(argv[5]);

    wise_gpio_cfg(&gpio_cfg);
    printf("GPIO configured successfully\n");
    return 0;
}

static int _readCmd(int argc, char **argv)
{
    if (argc < 2) {
        printf("Usage: gpio read <pin_idx>\n");
        return 0;
    }

    uint8_t pin_idx    = atoi(argv[1]);
    GPIO_STATUS status = wise_gpio_read(pin_idx);
    printf("GPIO %d status: %s\n", pin_idx,
           status == GPIO_HIGH ? "HIGH" : "LOW");
    return 0;
}

static int _writeCmd(int argc, char **argv)
{
    if (argc < 3) {
        printf("Usage: gpio write <pin_idx> <status>\n");
        return 0;
    }

    uint8_t pin_idx    = atoi(argv[1]);
    GPIO_STATUS status = atoi(argv[2]);
    wise_gpio_write(pin_idx, status);
    printf("GPIO %d set to %s\n", pin_idx,
           status == GPIO_HIGH ? "HIGH" : "LOW");
    return 0;
}

static int _toggleCmd(int argc, char **argv)
{
    if (argc < 2) {
        printf("Usage: gpio toggle <pin_idx>\n");
        return 0;
    }

    uint8_t pin_idx = atoi(argv[1]);
    wise_gpio_toggle(pin_idx);
    printf("GPIO %d toggled\n", pin_idx);
    return 0;
}

static int _demoCmd(int argc, char **argv)
{
    printf("Running GPIO demo...\n");

    uint8_t pin = 5;
    printf("Configuring GPIO %d as output...\n", pin);
    WISE_GPIO_CFG_T gpio_cfg = {.pin_idx   = pin,
                                .mode      = MODE_GPIO,
                                .direction = GPIO_DIR_OUTPUT,
                                .int_en    = 0,
                                .int_type  = 0};
    wise_gpio_init();
    wise_gpio_cfg(&gpio_cfg);

    printf("Toggling GPIO %d 5 times\n", pin);
    for (int i = 0; i < 5; i++) {
        wise_gpio_toggle(pin);
        wise_tick_delay_ms(1000);
    }

    printf("GPIO demo finished.\n");
    return 0;
}

struct debug_module{
    uint8_t     target_idx;
    const char *module_name;
};

static int _debugCmd(int argc, char **argv)
{
   struct debug_module dbg_modules[] = {
        {  3, "PMU"   },
        {  4, "MAC"   },
        { 17, "CMU"   },
        { 19, "ANCTL" },
    };

    if (argc != 5) {
        printf("Usage: gpio dbg <pin_idx(0-15)> <dbg_target_idx> <signal_idx> <bus_idx>\n");
        return 0;
    }

    GPIO_DBG_CFG_INFO gpio_dbg_cfg = {0};
    
    gpio_dbg_cfg.pin_idx = strtoul(argv[1], NULL, 10);
    if (gpio_dbg_cfg.pin_idx > 15) {
        printf("pin index must be 0-15\n");
        return 0;
    }

    gpio_dbg_cfg.dbg_target_idx = strtoul(argv[2], NULL, 10);

    const char *module_name = NULL;
    for (int i = 0; i < (int)(sizeof(dbg_modules) / sizeof(dbg_modules[0])); i++) {
        if (dbg_modules[i].target_idx == gpio_dbg_cfg.dbg_target_idx) {
            module_name = dbg_modules[i].module_name;
            break;
        }
    }
    if (!module_name) {
        printf("Unsupported dbg_target_idx: %u\n", gpio_dbg_cfg.dbg_target_idx);
        return 0;
    }

    gpio_dbg_cfg.signal_idx  = strtoul(argv[3], NULL, 10);
    gpio_dbg_cfg.dbg_bus_idx = strtoul(argv[4], NULL, 10);
    printf("Debug module: %s\n", module_name);

    WISE_GPIO_CFG_T gpio_cfg = {.pin_idx   = gpio_dbg_cfg.pin_idx,
                                .mode      = MODE_DEBUG,
                                .direction = GPIO_DIR_OUTPUT,
                                .int_en    = 0,
                                .int_type  = 0};
    wise_gpio_init();
    wise_gpio_cfg(&gpio_cfg);
    
    //gpio dbg setting does not support API layers
    hal_intf_gpio_set_debug_bus(&gpio_dbg_cfg);


    return 0;
}

static int _gioCmd(int argc, char **argv)
{
    uint8_t gpio_pin_idx = 0;
    uint8_t gio_fun      = 0;

    if (argc < 3) {
        printf("Usage: gpio gio <pin_idx(2-4)> <gio_fun(0/2/6)>\n");
        return 0;
    }

    gpio_pin_idx = strtoul(argv[1], NULL, 10);
    if (gpio_pin_idx > 4 || gpio_pin_idx < 2) {
        printf("GIO pin index is between 2 to 4\n");
        return 0;
    }

    gio_fun = strtoul(argv[2], NULL, 10);
    if (gio_fun != 0 && gio_fun != 2 && gio_fun != 6) {
        printf("gio_fun must be 0, 2, or 6\n");
        return 0;
    }

    GPIO_GIO_CFG_INFO gpio_gio_cfg = {.pin_idx = gpio_pin_idx,
                                      .gio_fun = gio_fun};

    WISE_GPIO_CFG_T gpio_cfg = {.pin_idx   = gpio_pin_idx,
                                .mode      = MODE_PERI_2,
                                .direction = GPIO_DIR_OUTPUT,
                                .int_en    = 0,
                                .int_type  = 0};
    wise_gpio_init();
    wise_gpio_cfg(&gpio_cfg);

    //gpio gio setting does not support API layers
    hal_intf_gpio_set_gio_fun(&gpio_gio_cfg);

    printf("GPIO %d GIO fun set to %d\n", gpio_pin_idx, gio_fun);
    return 0;
}


static int _testCmd(int argc, char **argv)
{
    if (argc < 2) {
        printf("usage: gpio test [pin]\n");
        return 0;
    }

    uint8_t pin_idx = strtoul(argv[1], NULL, 10);

    printf("test: gpio %d set out\n", pin_idx);

    WISE_GPIO_CFG_T gpio_cfg = {.pin_idx   = pin_idx,
                                .mode      = MODE_GPIO,
                                .direction = GPIO_DIR_OUTPUT,
                                .int_en    = 0,
                                .int_type  = 0};

    wise_gpio_init();
    wise_gpio_cfg(&gpio_cfg);

    //for function test
    
    wise_gpio_write(pin_idx,1);
    wise_tick_delay_ms(100);
    wise_gpio_write(pin_idx,0);
    wise_tick_delay_ms(100);
    wise_gpio_write(pin_idx,1);
    wise_tick_delay_ms(100);
    wise_gpio_write(pin_idx,0);
    wise_tick_delay_ms(100);
    wise_gpio_write(pin_idx,1);
    

    return 0;
}


#endif /* SHELL_GPIO */
