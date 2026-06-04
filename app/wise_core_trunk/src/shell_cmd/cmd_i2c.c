/*
 * Copyright (C) 2025 Elite Semiconductor Microelectronics Technology Inc
 * All rights reserved.
 *
 */
#include "es_platform_components.h"
#if SHELL_I2C

#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "wise_core.h"
#include "shell_utils.h"
#include "api/wise_gpio_api.h"
#include "api/wise_i2c_api.h"
#include "api/wise_sys_api.h"
#include "api/wise_tick_api.h"
#include "drv/hal_drv_i2c.h"
#include "functions/fmt_print.h"

#include "wise_shell_v2/src/shell.h"

/* ================== Config ================== */
#define DMA_DISABLE          0
#define DMA_TX_EN            0x01
#define DMA_RX_EN            0x02
#define I2C_TEST_BUF_LEN    0xFF
#define I2C_SLAVE_DEMO_REG_COUNT 4096u
#define I2C_LISTEN_INNER_WAIT_MAX (10000u)
#define I2C_SCAN_WAIT_MAX   (5u)
#define I2C_SLAVE_WATCHDOG_MS    500u
#define I2C_XFER_DONE_TIMEOUT_MS 1000u

/* ================== Globals ================== */
volatile uint8_t i2c_slave_cmd_handler;
volatile int8_t  i2c_transfer_end_status     = WISE_FAIL;
volatile int8_t  i2c_transfer_addr_hit_status = WISE_FAIL;
static uint8_t   testArray[I2C_TEST_BUF_LEN] = {0};
static uint8_t   recvArray[I2C_TEST_BUF_LEN] = {0};
static WISE_I2C_CONF_T g_cfg_shadow[2];
static bool      g_cfg_valid[2] = {false, false};
static bool      g_intf_open[2] = {false, false};
static uint8_t   g_current_i2c_intf = 0;
static bool      g_current_i2c_valid = false;
static uint8_t   g_slave_demo_regs[2][I2C_SLAVE_DEMO_REG_COUNT];
static uint8_t   g_slave_demo_tx_buf[2][I2C_TEST_BUF_LEN];
static uint32_t  g_slave_demo_reg_ptr[2] = {0u, 0u};
static bool      i2cInitOK = false;
static bool      hI2cCmd   = false;
static uint8_t   i2cCmd    = 0;
static bool      g_slave_demo_read_phase[2] = {false, false};
static bool      g_slave_demo_tx_valid[2] = {false, false};
static uint32_t  g_slave_demo_tx_reg[2] = {0u, 0u};
static uint16_t  g_slave_demo_tx_len[2] = {0};

/* Used by main.c for I2C slave app-level RX buffer */
uint8_t g_rx_buf[20];

/* ================== Forward declarations ====== */
static int _helpCmd(int argc, char **argv);
static int _initCmd(int argc, char **argv);
static int _deinitCmd(int argc, char **argv);
static int _configCmd(int argc, char **argv);
static int _scanCmd(int argc, char **argv);
static int _statusCmd(int argc, char **argv);
static int _freqCmd(int argc, char **argv);
static int _readCmd(int argc, char **argv);
static int _writeCmd(int argc, char **argv);
static int _readRawCmd(int argc, char **argv);
static int _writeRawCmd(int argc, char **argv);
static int _sendCmd(int argc, char **argv);
static int _recvCmd(int argc, char **argv);
static int _slaveListenCmd(int argc, char **argv);
static int _slave9006Cmd(int argc, char **argv);
static void _slave_demo_reset(uint8_t i2cIntf);
static uint32_t _slave_demo_parse_reg_addr(const uint8_t *buf, uint32_t len);
static void _slave_demo_prepare_tx(uint8_t i2cIntf);
static void _slave_demo_commit_write(uint8_t i2cIntf, const uint8_t *buf, uint32_t len);

#if HAL_I2C_DEBUG_TRACE_ENABLE
static const char *_i2c_dbg_evt_name(uint8_t evt)
{
    switch (evt) {
    case 1: return "ADDR";
    case 2: return "FEMP";
    case 3: return "BYTE";
    case 4: return "FFUL";
    case 5: return "CMPL";
    default: return "UNK";
    }
}
#endif

static void _i2c_trace_reset(uint8_t i2cIntf)
{
#if HAL_I2C_DEBUG_TRACE_ENABLE
    hal_drv_i2c_debug_trace_reset(i2cIntf);
#else
    (void)i2cIntf;
#endif
}

static void _i2c_trace_dump(uint8_t i2cIntf, const char *tag)
{
#if HAL_I2C_DEBUG_TRACE_ENABLE
    HAL_I2C_DEBUG_TRACE_T trace[16];
    uint8_t count = hal_drv_i2c_debug_trace_copy(i2cIntf, trace, 16);

    printf("[I2CDBG][%s][I2C%u] count=%u, addr_hit=%d, done=%d, rx_count=%u\n",
           tag ? tag : "-",
           i2cIntf,
           count,
           i2c_transfer_addr_hit_status,
           i2c_transfer_end_status,
           wise_i2c_slave_get_rx_count(i2cIntf));

    for (uint8_t i = 0; i < count; ++i) {
        printf("  %u %s tx=%u rx=%u st=%02x\n",
               i,
               _i2c_dbg_evt_name(trace[i].evt),
               trace[i].tx_len,
               trace[i].rx_len,
               trace[i].status_lsb);
    }
#else
    (void)i2cIntf;
    (void)tag;
#endif
}

/* ================== Command Table ============= */
static const shell_command_t i2c_subcmds[] = {
    SHELL_CMD(help,     _helpCmd,        "Show help for I2C commands"),
    SHELL_CMD(init,     _initCmd,        "Initialize an I2C controller (0 or 1)"),
    SHELL_CMD(deinit,   _deinitCmd,      "Deinitialize an I2C controller"),
    SHELL_CMD(config,   _configCmd,      "Configure role/speed/DMA: -m|-s <addr> [-f hz] [-d] [-10]"),
    SHELL_CMD(status,   _statusCmd,      "Show I2C interface state and configuration"),
    SHELL_CMD(scan,     _scanCmd,        "Scan bus for responding slave addresses"),
    SHELL_CMD(freq,     _freqCmd,        "Change bus frequency on the fly"),
    SHELL_CMD(read,     _readCmd,        "Master register read (addr + reg + count)"),
    SHELL_CMD(write,    _writeCmd,       "Master register write (addr + reg + data)"),
    SHELL_CMD(readraw,  _readRawCmd,     "Master raw read without register address"),
    SHELL_CMD(writeraw, _writeRawCmd,    "Master raw write without register address"),
    SHELL_CMD(listen,   _slaveListenCmd, "Enter slave listen mode (Ctrl+C to exit)"),
    SHELL_CMD(slave9006, _slave9006Cmd,  "Slave 0x38: reply 0x9006 to cmd 0x05"),
    SHELL_CMD(send,     _sendCmd,        "Send test pattern 0x00..N (debug helper)"),
    SHELL_CMD(recv,     _recvCmd,        "Receive raw bytes (debug helper)"),
};

SHELL_CMD_GROUP_AUTO(i2c, i2c_subcmds, "I2C commands");

/* ================== Utilities =============== */
static int _parse_token_bytes(const char *token, uint8_t *out, uint32_t *cursor, uint32_t max_len)
{
    const char *p = token;
    while (*p) {
        while (*p == ',' || *p == ' ' || *p == '\t') {
            p++;
        }
        if (!*p) {
            break;
        }

        const char *q = p;
        while (*q && *q != ',') {
            q++;
        }

        char tmp[16];
        size_t n = (size_t)(q - p);
        if (n >= sizeof(tmp)) {
            return -1;
        }
        memcpy(tmp, p, n);
        tmp[n] = '\0';

        uint32_t v;
        if (!parse_u32_dec_hex(tmp, &v) || v > 0xFF) {
            return -1;
        }
        if (*cursor >= max_len) {
            return -1;
        }

        out[(*cursor)++] = (uint8_t)v;

        p = q;
    }
    return 0;
}

static int _parse_bytes_list(int first_arg_idx, int argc, char **argv,
                             uint8_t *out, uint32_t *out_len, uint32_t max_len)
{
    *out_len = 0;
    if (first_arg_idx >= argc) {
        return -1;
    }

    for (int i = first_arg_idx; i < argc; ++i) {
        if (_parse_token_bytes(argv[i], out, out_len, max_len) != 0) {
            return -1;
        }
    }
    return 0;
}

void _print_hexdump(const uint8_t *buf, uint32_t len, uint32_t bytes_per_line)
{
    if (!buf || len == 0) {
        printf("(no data)\n");
        return;
    }
    if (bytes_per_line == 0) {
        bytes_per_line = 16;
    }

    printf("length = %u bytes\n", (unsigned)len);
    for (uint32_t off = 0; off < len; off += bytes_per_line) {
        uint32_t line_len = (len - off > bytes_per_line) ? bytes_per_line : (len - off);

        printf("%04X: ", (unsigned)off);

        for (uint32_t i = 0; i < bytes_per_line; ++i) {
            if (i < line_len) {
                printf("%02X ", buf[off + i]);
            } else {
                printf("   ");
            }
            if (i == 7) {
                printf(" ");
            }
        }

        printf("\n");
    }
}

static inline int _arm_i2c_receive(uint8_t i2cIntf, uint8_t *buf, uint32_t len)
{
    i2c_transfer_addr_hit_status = WISE_FAIL;
    i2c_transfer_end_status      = WISE_FAIL;
    g_slave_demo_read_phase[i2cIntf] = false;
    wise_i2c_slave_set_tx_buf(i2cIntf, g_slave_demo_tx_buf[i2cIntf], 0);
    return wise_i2c_slave_arm_rx(i2cIntf, buf, len);
}

static void _slave_demo_reset(uint8_t i2cIntf)
{
    if (i2cIntf > 1) {
        return;
    }

    for (uint32_t i = 0; i < I2C_SLAVE_DEMO_REG_COUNT; ++i) {
        g_slave_demo_regs[i2cIntf][i] = (uint8_t)(i & 0xFFu);
    }
    memset(g_slave_demo_tx_buf[i2cIntf], 0, sizeof(g_slave_demo_tx_buf[i2cIntf]));
    g_slave_demo_reg_ptr[i2cIntf] = 0u;
    g_slave_demo_read_phase[i2cIntf] = false;
    g_slave_demo_tx_valid[i2cIntf] = false;
    g_slave_demo_tx_reg[i2cIntf] = 0u;
    g_slave_demo_tx_len[i2cIntf] = 0u;
}

static uint32_t _slave_demo_parse_reg_addr(const uint8_t *buf, uint32_t len)
{
    uint32_t reg = 0u;

    if (buf == NULL || len == 0u) {
        return 0u;
    }

    for (uint32_t i = 0; i < len; ++i) {
        reg = (reg << 8) | buf[i];
    }

    return reg % I2C_SLAVE_DEMO_REG_COUNT;
}

static void _slave_demo_prepare_tx(uint8_t i2cIntf)
{
    uint32_t cmd_len;
    uint32_t reg;
    uint32_t avail;

    if (i2cIntf > 1 || !g_cfg_valid[i2cIntf] || g_cfg_shadow[i2cIntf].role != I2C_SLAVE) {
        return;
    }

    cmd_len = wise_i2c_slave_get_rx_count(i2cIntf);
    if (cmd_len == 0u) {
        reg = g_slave_demo_reg_ptr[i2cIntf] % I2C_SLAVE_DEMO_REG_COUNT;
    } else {
        reg = _slave_demo_parse_reg_addr(recvArray, 1u);
        /* Don't update g_slave_demo_reg_ptr here — only commit_write
         * (for len > 1 data writes) should do that.  Updating here
         * would let a probe [SLA+W][0x00][P] clobber the pointer. */
    }

    avail = I2C_SLAVE_DEMO_REG_COUNT - reg;
    if (avail == 0u) {
        avail = 1u;
    }
    if (avail > I2C_TEST_BUF_LEN) {
        avail = I2C_TEST_BUF_LEN;
    }

    memcpy(g_slave_demo_tx_buf[i2cIntf], &g_slave_demo_regs[i2cIntf][reg], avail);
    g_slave_demo_tx_valid[i2cIntf] = true;
    g_slave_demo_tx_reg[i2cIntf] = reg;
    g_slave_demo_tx_len[i2cIntf] = (uint16_t)avail;
    wise_i2c_slave_set_tx_buf(i2cIntf, g_slave_demo_tx_buf[i2cIntf], (uint16_t)avail);
}

static void _slave_demo_commit_write(uint8_t i2cIntf, const uint8_t *buf, uint32_t len)
{
    uint32_t reg;
    uint32_t data_len;

    if (i2cIntf > 1 || buf == NULL || len == 0u ||
        !g_cfg_valid[i2cIntf] || g_cfg_shadow[i2cIntf].role != I2C_SLAVE) {
        return;
    }

    reg = _slave_demo_parse_reg_addr(buf, 1u);
    g_slave_demo_read_phase[i2cIntf] = false;

    if (len <= 1u) {
        /*
         * 1-byte write: either a bus probe [SLA+W][0x00][P] or the
         * write-phase of a repeated-start mem_read [SLA+W][reg][Sr].
         *
         * Do NOT update reg_ptr here — probes send dummy 0x00 which
         * would clobber the pointer.  For Sr reads, the AddrHit ISR
         * callback already handles prepare_tx by parsing rx_count
         * directly (FIFO is drained before the read-phase AddrHit).
         */
        return;
    }

    g_slave_demo_reg_ptr[i2cIntf] = reg;
    data_len = len - 1u;
    if (reg + data_len > I2C_SLAVE_DEMO_REG_COUNT) {
        data_len = I2C_SLAVE_DEMO_REG_COUNT - reg;
    }

    memcpy(&g_slave_demo_regs[i2cIntf][reg], &buf[1], data_len);
    printf("[I2CDEMO][I2C%u] write reg=0x%02X len=%u first=%02X\n",
           (unsigned)i2cIntf,
           (unsigned)reg,
           (unsigned)data_len,
           buf[1]);
    printf("[I2CDEMO][I2C%u] stored reg=0x%02X data=%02X %02X %02X %02X\n",
           (unsigned)i2cIntf,
           (unsigned)reg,
           g_slave_demo_regs[i2cIntf][reg],
           g_slave_demo_regs[i2cIntf][(reg + 1u) % I2C_SLAVE_DEMO_REG_COUNT],
           g_slave_demo_regs[i2cIntf][(reg + 2u) % I2C_SLAVE_DEMO_REG_COUNT],
           g_slave_demo_regs[i2cIntf][(reg + 3u) % I2C_SLAVE_DEMO_REG_COUNT]);
}

uint8_t _wait_transfer_and_get_count(uint8_t i2cIntf)
{
    uint8_t count = 0;

    while (i2c_slave_cmd_handler && (i2c_transfer_addr_hit_status == WISE_FAIL)) {
        if (shell_poll_break()) {
            i2c_slave_cmd_handler = 0;
            break;
        }
    }

    if (!i2c_slave_cmd_handler) {
        return 0;
    }

    printf("\nI2C Address Hit\n");

    for (unsigned wait_loop = 0; wait_loop < I2C_LISTEN_INNER_WAIT_MAX; ++wait_loop) {
        count = wise_i2c_slave_get_rx_count(i2cIntf);
        if (count != 0u && g_cfg_valid[i2cIntf] && g_cfg_shadow[i2cIntf].role == I2C_SLAVE) {
            _slave_demo_prepare_tx(i2cIntf);
        }
        if (i2c_transfer_end_status == WISE_SUCCESS || count != 0) {
            break;
        }
        if (shell_poll_break()) {
            i2c_slave_cmd_handler = 0;
            break;
        }
    }

    if (i2c_transfer_end_status != WISE_SUCCESS) {
        count = wise_i2c_slave_get_rx_count(i2cIntf);
    } else if (count == 0) {
        /*
         * Small slave writes can drain into the RX buffer only when CMPL fires.
         * Refresh the final count after transfer completion so listen mode does
         * not mistakenly treat a completed RX as an empty transaction.
         */
        count = wise_i2c_slave_get_rx_count(i2cIntf);
    }

    return count;
}

/* ================== Callbacks =============== */
static void _i2c_event_cb(uint8_t i2c_channel, uint32_t i2c_event, void *context)
{
    (void)i2c_channel;
    (void)context;
    if (i2c_event == WISE_I2C_EVENT_TRANSFER_DONE) {
        i2c_transfer_end_status = WISE_SUCCESS;
    }
    if (i2c_event == WISE_I2C_EVENT_ADDRESS_HIT) {
        i2c_transfer_addr_hit_status = WISE_SUCCESS;
        if (i2c_channel <= 1 && g_cfg_valid[i2c_channel] &&
            g_cfg_shadow[i2c_channel].role == I2C_SLAVE) {
            _slave_demo_prepare_tx(i2c_channel);
            g_slave_demo_read_phase[i2c_channel] = true;
        }
    }
}

/* ================== GPIO ==================== */
static void _i2c_io_config(uint8_t i2c_channel)
{
    if (i2c_channel > 1) {
        printf("[I2C] invalid channel: %u\n", i2c_channel);
        return;
    }

    bool need_tcxo = false;
    bool need_swd  = false;

#if ES_DEVICE_PIO
    const uint8_t i2c_pio_cfg[2][2][2] = {
        {   /* I2C0 */
            { MODE_PIO_FUNC_I2C0_SCL, 2 },
            { MODE_PIO_FUNC_I2C0_SDA, 3 },
        },
        {   /* I2C1 */
            { MODE_PIO_FUNC_I2C1_SCL, 7 },
            { MODE_PIO_FUNC_I2C1_SDA, 8 },
        }
    };

    printf("[I2C%u][PIO] configuring 2 pins\n", i2c_channel);

    for (int i = 0; i < 2; i++) {
        uint8_t pin = i2c_pio_cfg[i2c_channel][i][1];
        if (pin == 10) need_tcxo = true;
        if (pin == 14 || pin == 15) need_swd = true;
    }

#else
    WISE_GPIO_CFG_T i2c_io_cfg[2][2] = {
        {   /* I2C0 */
            {4, MODE_PERI_1, GPIO_DIR_INPUT, GPIO_INT_DISABLE, GPIO_INT_TYPE_NONE},
            {5, MODE_PERI_1, GPIO_DIR_INPUT, GPIO_INT_DISABLE, GPIO_INT_TYPE_NONE}
        },
        {   /* I2C1 */
            {8, MODE_PERI_1, GPIO_DIR_INPUT, GPIO_INT_DISABLE, GPIO_INT_TYPE_NONE},
            {9, MODE_PERI_1, GPIO_DIR_INPUT, GPIO_INT_DISABLE, GPIO_INT_TYPE_NONE}
        }
    };

    printf("[I2C%u][GPIO] configuring 2 pins\n", i2c_channel);

    for (int i = 0; i < 2; i++) {
        uint8_t pin = i2c_io_cfg[i2c_channel][i].pin;
        if (pin == 10) need_tcxo = true;
        if (pin == 14 || pin == 15) need_swd = true;
    }
#endif

    if (need_swd) {
        wise_sys_swd_config(false);
        printf("  [CFG] SWD disabled (pin14/15 in use)\n");
    }

    if (need_tcxo) {
        wise_sys_tcxo_config(false);
        printf("  [CFG] TCXO disabled (pin10 in use)\n");
    }

#if ES_DEVICE_PIO
    for (int i = 0; i < 2; i++) {
        uint8_t func = i2c_pio_cfg[i2c_channel][i][0];
        uint8_t pin  = i2c_pio_cfg[i2c_channel][i][1];

        wise_gpio_func_cfg(pin, func);

        printf("  Pin %2u -> %-12s (func=%u)\n",
               pin, gpio_pin_func_to_str(func), func);
    }
#else
    for (int i = 0; i < 2; i++) {
        wise_gpio_cfg(&i2c_io_cfg[i2c_channel][i]);

        printf("  Pin %2u -> mode=%d, dir=%d\n",
               i2c_io_cfg[i2c_channel][i].pin,
               i2c_io_cfg[i2c_channel][i].mode,
               i2c_io_cfg[i2c_channel][i].dir);
    }
#endif
}

/* ================== Shared helpers ========== */

static int _register_cb(uint8_t idx)
{
    if (wise_i2c_register_event_callback(idx, _i2c_event_cb, NULL) == WISE_SUCCESS) {
        printf("I2C %d callback registered\n", idx);
        i2c_transfer_end_status = WISE_FAIL;
        return 0;
    }
    printf("I2C callback register failed for channel %d\n", idx);
    return -1;
}

static const char *_timing_profile_str(uint8_t s)
{
    switch (s) {
    case 0:  return "Standard-mode";
    case 1:  return "Fast-mode";
    case 2:  return "Fast-mode Plus";
    default: return "Unknown-mode";
    }
}

static uint8_t _timing_profile_from_bus_hz(uint32_t bus_hz)
{
    if (bus_hz <= 100000u) {
        return E_I2C_CLOCK_SEL_100K;
    }
    if (bus_hz <= 400000u) {
        return E_I2C_CLOCK_SEL_400K;
    }
    return E_I2C_CLOCK_SEL_1M;
}

static int _parse_bus_hz(const char *s, uint32_t *bus_hz)
{
    if (!parse_u32_dec_hex(s, bus_hz) || *bus_hz == 0u) {
        return -1;
    }

    return 0;
}


static int _get_current_i2c_intf(uint8_t *i2cIntf)
{
    if (i2cIntf == NULL) {
        return -1;
    }
    if (!g_current_i2c_valid) {
        printf("No active I2C interface. Use 'i2c init <intf>' first.\n");
        return -1;
    }
    *i2cIntf = g_current_i2c_intf;
    return 0;
}

static int _get_effective_i2c_intf(int argc, char **argv, int intf_arg_idx, uint8_t *i2cIntf)
{
    if (i2cIntf == NULL) {
        return -1;
    }

    if (argc > intf_arg_idx) {
        uint8_t parsed = (uint8_t)strtoul(argv[intf_arg_idx], NULL, 10);
        if (parsed > 1) {
            printf("intf must be 0 or 1\n");
            return -1;
        }
        *i2cIntf = parsed;
        return 0;
    }

    return _get_current_i2c_intf(i2cIntf);
}

static int _require_open_i2c(uint8_t i2cIntf)
{
    if (i2cIntf > 1 || !g_intf_open[i2cIntf]) {
        printf("I2C %u not initialized. Use 'i2c init %u' first.\n", i2cIntf, i2cIntf);
        return -1;
    }
    return 0;
}

static int _require_configured_i2c(uint8_t i2cIntf)
{
    if (_require_open_i2c(i2cIntf) != 0) {
        return -1;
    }
    if (!g_cfg_valid[i2cIntf]) {
        printf("I2C %u not configured. Use 'i2c config ...' first.\n", i2cIntf);
        return -1;
    }
    return 0;
}

static int _require_master_config(uint8_t i2cIntf)
{
    if (_require_configured_i2c(i2cIntf) != 0) {
        return -1;
    }
    if (g_cfg_shadow[i2cIntf].role != I2C_MASTER) {
        printf("I2C %u is not in master mode. Use 'i2c config -m' first.\n", i2cIntf);
        return -1;
    }
    return 0;
}

static void _sync_shadow_effective_hz(uint8_t i2cIntf)
{
    uint32_t actual_bus_hz = 0u;

    if (i2cIntf > 1 || !g_cfg_valid[i2cIntf]) {
        return;
    }

    if (wise_i2c_get_effective_bus_hz(i2cIntf, &actual_bus_hz) == WISE_SUCCESS) {
        g_cfg_shadow[i2cIntf].actual_bus_hz = actual_bus_hz;
    }
}

static void _set_default_cfg(uint8_t i2cIntf)
{
    g_cfg_shadow[i2cIntf] = (WISE_I2C_CONF_T) {
        .i2c_idx        = i2cIntf,
        .role           = I2C_MASTER,
        .i2cEn          = I2C_ENABLE,
        .dmaEn          = 0,
        .speedMode      = E_I2C_CLOCK_SEL_100K,
        .bus_hz         = 100000u,
        .actual_bus_hz  = 0u,
        .addressing     = I2C_ADDR_7_BITS,
        .dir            = 0,
        .target_address = 0x01,
    };
    _slave_demo_reset(i2cIntf);
}

static int _init_i2c_intf(uint8_t i2cIntf)
{
    if (i2cIntf > 1) {
        printf("intf must be 0 or 1\n");
        return -1;
    }

    wise_i2c_init();
    wise_i2c_open(i2cIntf);

    (void)_register_cb(i2cIntf);
    _i2c_io_config(i2cIntf);
    _set_default_cfg(i2cIntf);
    g_intf_open[i2cIntf] = true;
    g_cfg_valid[i2cIntf] = false;
    g_current_i2c_intf = i2cIntf;
    g_current_i2c_valid = true;
    printf("I2C %u initialized and selected as current interface\n", i2cIntf);
    return 0;
}

static int _wait_for_transfer_done(void)
{
    uint32_t start = wise_tick_get_counter();

    while (i2c_transfer_end_status == WISE_FAIL) {
        if ((wise_tick_get_counter() - start) >= MS_TO_CLK(I2C_XFER_DONE_TIMEOUT_MS)) {
            return -1;
        }
        __NOP();
    }
    return (i2c_transfer_end_status == WISE_SUCCESS) ? 0 : -1;
}

static int _do_transfer_once(uint8_t i2cIntf, uint8_t *buf, uint32_t nbytes, bool is_send)
{
    i2c_transfer_end_status = WISE_FAIL;
    _i2c_trace_reset(i2cIntf);

    int32_t rc = is_send ? wise_i2c_send_nbyte(i2cIntf, buf, nbytes)
                         : wise_i2c_recv_nbyte(i2cIntf, buf, nbytes);

    if (rc == WISE_FAIL) {
        printf("I2C %d %s failed\n", i2cIntf, is_send ? "transmission" : "reception");
        _i2c_trace_dump(i2cIntf, is_send ? "send-start-fail" : "recv-start-fail");
        return -1;
    }

    printf("I2C %d %s start (count=%u)\n", i2cIntf,
           is_send ? "transmission" : "reception", (unsigned)nbytes);
    printf("wait to %s...\n", is_send ? "send" : "recv");

    if (_wait_for_transfer_done() != 0) {
        printf("I2C %d %s wait failed\n", i2cIntf,
               is_send ? "transmission" : "reception");
        _i2c_trace_dump(i2cIntf, is_send ? "send-wait-fail" : "recv-wait-fail");
        return -1;
    }

    _i2c_trace_dump(i2cIntf, is_send ? "send-done" : "recv-done");

    printf("%s data:\n", is_send ? "send" : "recv");
    _print_hexdump(buf, nbytes, 16);
    printf("I2C %d %s complete\n", i2cIntf,
           is_send ? "transmission" : "receive");
    return 0;
}

/* ================== Commands ================= */

/* ---------- help ---------- */
static int _helpCmd(int argc, char **argv)
{
    const char *topic = (argc >= 2) ? argv[1] : NULL;

    if (topic == NULL) {
        printf(
        "\n"
        "=== I2C Help ===\n"
        "\n"
        "Quick start (master, board A):\n"
        "  i2c init 0                              # initialize I2C0\n"
        "  i2c config -m -f 100000                  # master, 100 kHz\n"
        "  i2c scan                                 # scan for devices on the bus\n"
        "  i2c read 0x25 0x00 16                    # read 16 bytes from reg 0x00\n"
        "  i2c write 0x25 0x10 0xAA 0xBB            # write 2 bytes to reg 0x10\n"
        "\n"
        "Quick start (slave, board B):\n"
        "  i2c init 0                              # initialize I2C0\n"
        "  i2c config -s 0x25                       # slave, addr 0x25\n"
        "  i2c listen                               # enter listen mode (Ctrl+C to exit)\n"
        "\n"
        "Commands:\n"
        "  init <intf>         Initialize I2C controller (intf: 0 or 1)\n"
        "  deinit <intf>       Deinitialize and release I2C controller\n"
        "  config -m|-s ...    Configure role, speed, addressing, DMA\n"
        "  status [intf]       Show interface state and configuration\n"
        "  scan [intf]         Scan bus for responding slave addresses (master only)\n"
        "  freq <hz>           Change bus frequency without full reconfiguration\n"
        "  read <a> <r> <n>    Master register read: addr, reg, count [reg_len]\n"
        "  write <a> <r> <d..> Master register write: addr, reg, data [--reglen=N]\n"
        "  readraw <a> <n>     Master raw read without register address phase\n"
        "  writeraw <a> <d..>  Master raw write without register address phase\n"
        "  listen              Enter slave listen mode with demo register map\n"
        "  send <count>        Debug: send test pattern 0x00..N on current intf\n"
        "  recv <count>        Debug: receive raw bytes on current intf\n"
        "\n"
        "Type 'i2c help <cmd>' for detailed usage of each command.\n"
        "\n");
        return 0;
    }

    if (strcmp(topic, "init") == 0) {
        printf("usage: i2c init <intf>\n"
               "  intf: 0 = I2C0, 1 = I2C1\n"
               "\n"
               "  Initialize the I2C controller hardware, register the event callback,\n"
               "  configure GPIO pins, and select it as the current interface.\n"
               "  After init, use 'i2c config' to set role and bus parameters before\n"
               "  performing any transfer.\n"
               "\n"
               "example:\n"
               "  i2c init 0\n");
    } else if (strcmp(topic, "deinit") == 0) {
        printf("usage: i2c deinit <intf>\n"
               "  intf: 0 = I2C0, 1 = I2C1\n"
               "\n"
               "  Unregister event callback, close the I2C channel, and clear all\n"
               "  shell state (configuration, current-intf selection) for this channel.\n"
               "\n"
               "example:\n"
               "  i2c deinit 0\n");
    } else if (strcmp(topic, "config") == 0) {
        printf("usage: i2c config -m [-f <hz>] [-d] [-10]\n"
               "       i2c config -s <own_addr> [-f <hz>] [-d] [-10]\n"
               "\n"
               "  Configure the current I2C interface. Must be called after 'i2c init'\n"
               "  and before any bus operations (scan, read, write, listen).\n"
               "\n"
               "  -m         : configure as master (required, or use -s).\n"
               "  -s <addr>  : configure as slave with own address (hex/dec).\n"
               "  -f <hz>    : target bus rate in Hz (default 100000).\n"
               "                Master: sets SCL frequency.\n"
               "                Slave:  sets timing profile to match expected bus rate.\n"
               "  -d         : enable DMA transfers (default off).\n"
               "  -10        : use 10-bit addressing (default 7-bit).\n"
               "\n"
               "examples:\n"
               "  i2c config -m                       # master, 100 kHz\n"
               "  i2c config -m -f 400000             # master, 400 kHz\n"
               "  i2c config -m -f 400000 -d          # master, 400 kHz, DMA\n"
               "  i2c config -s 0x25                   # slave, addr 0x25\n"
               "  i2c config -s 0x25 -f 400000         # slave, addr 0x25, 400 kHz\n"
               "  i2c config -m -f 100000 -10 -d       # master, 10-bit, DMA\n");
    } else if (strcmp(topic, "status") == 0) {
        printf("usage: i2c status [intf]\n"
               "\n"
               "  Show the initialization state, configuration, and current-intf\n"
               "  selection for the specified interface. Without intf, shows both\n"
               "  I2C0 and I2C1.\n"
               "\n"
               "  Displays: role, timing profile, target/actual bus Hz, addressing\n"
               "  mode, own address, and DMA state.\n"
               "\n"
               "examples:\n"
               "  i2c status      # show all interfaces\n"
               "  i2c status 0    # show I2C0 only\n");
    } else if (strcmp(topic, "scan") == 0) {
        printf("usage: i2c scan [intf]\n"
               "\n"
               "  Probe all 7-bit addresses (0x03..0x77) on the bus and print a\n"
               "  table of responding devices. Requires master mode.\n"
               "  Uses the current interface if intf is omitted.\n"
               "\n"
               "example:\n"
               "  i2c scan\n"
               "  i2c scan 1      # scan on I2C1\n");
    } else if (strcmp(topic, "freq") == 0) {
        printf("usage: i2c freq <hz>\n"
               "   or: i2c freq <intf> <hz>\n"
               "\n"
               "  Change the bus frequency without full reconfiguration.\n"
               "  In master mode, this changes the SCL clock frequency.\n"
               "  In slave mode, this updates the timing profile to match the\n"
               "  expected external bus rate.\n"
               "  Frequencies above Fast-mode Plus (~1 MHz) are rejected.\n"
               "\n"
               "examples:\n"
               "  i2c freq 400000         # set current intf to 400 kHz\n"
               "  i2c freq 1 100000       # set I2C1 to 100 kHz\n");
    } else if (strcmp(topic, "read") == 0) {
        printf("usage: i2c read <addr> <reg> <count> [reg_len]\n"
               "\n"
               "  Master register read: sends the register address, then reads\n"
               "  <count> bytes from the slave. Probes the device first.\n"
               "\n"
               "  addr    : target slave address (hex/dec, 7-bit).\n"
               "  reg     : register/memory address on the slave (hex/dec).\n"
               "  count   : number of bytes to read (max %u).\n"
               "  reg_len : register address length in bytes (default=1, max=4).\n"
               "\n"
               "  NOTE: the shell-slave demo register map only supports 1-byte\n"
               "  register addressing. reg_len > 1 works on the bus but the demo\n"
               "  slave uses only the first byte as the register address.\n"
               "\n"
               "examples:\n"
               "  i2c read 0x50 0x00 16          # read 16 bytes from reg 0x00\n"
               "  i2c read 0x50 0x0100 4 2       # 2-byte reg addr (real device)\n",
               (unsigned)I2C_TEST_BUF_LEN);
    } else if (strcmp(topic, "write") == 0) {
        printf("usage: i2c write <addr> <reg> <data...> [--reglen=N]\n"
               "\n"
               "  Master register write: sends the register address followed by\n"
               "  one or more data bytes. Probes the device first.\n"
               "\n"
               "  addr     : target slave address (hex/dec, 7-bit).\n"
               "  reg      : register/memory address on the slave (hex/dec).\n"
               "  data     : bytes to write (hex/dec, space-separated).\n"
               "  --reglen : register address length in bytes (default=1, max=4).\n"
               "\n"
               "  NOTE: the shell-slave demo register map only supports 1-byte\n"
               "  register addressing. --reglen > 1 works on the bus but the demo\n"
               "  slave uses only the first byte as the register address.\n"
               "\n"
               "examples:\n"
               "  i2c write 0x50 0x10 0xAA 0xBB\n"
               "  i2c write 0x50 0x0100 0xAA --reglen=2  # 2-byte reg addr\n");
    } else if (strcmp(topic, "readraw") == 0) {
        printf("usage: i2c readraw <addr> <count>\n"
               "\n"
               "  Master raw read: issue a read transaction without a preceding\n"
               "  register address phase. Supports both 7-bit and 10-bit addressing.\n"
               "  Probes the device first.\n"
               "\n"
               "  addr  : target slave address (hex/dec).\n"
               "  count : number of bytes to read (max %u).\n"
               "\n"
               "example:\n"
               "  i2c readraw 0x25 4\n",
               (unsigned)I2C_TEST_BUF_LEN);
    } else if (strcmp(topic, "writeraw") == 0) {
        printf("usage: i2c writeraw <addr> <data...>\n"
               "\n"
               "  Master raw write: send data bytes directly without a register\n"
               "  address phase. Supports both 7-bit and 10-bit addressing.\n"
               "  Probes the device first.\n"
               "\n"
               "  addr : target slave address (hex/dec).\n"
               "  data : bytes to write (hex/dec, space-separated).\n"
               "\n"
               "example:\n"
               "  i2c writeraw 0x25 0x11 0x22 0x33\n");
    } else if (strcmp(topic, "listen") == 0) {
        printf("usage: i2c listen\n"
               "\n"
               "  Enter slave listen mode on the current interface. The interface\n"
               "  must be configured as slave beforehand.\n"
               "\n"
               "  In listen mode the shell continuously receives data from the\n"
               "  master and serves a built-in demo register map (4096 bytes) so\n"
               "  that master read/write commands work out of the box for testing.\n"
               "\n"
               "  Press Ctrl+C to exit listen mode.\n"
               "\n"
               "prerequisite:\n"
               "  i2c init 0\n"
               "  i2c config -s 0x25\n"
               "  i2c listen\n");
    } else if (strcmp(topic, "send") == 0) {
        printf("usage: i2c send <count>\n"
               "\n"
               "  Debug helper: send a test pattern (0x00, 0x01, ... 0xN-1) of\n"
               "  <count> bytes on the current interface. Works in both master\n"
               "  and slave modes. Max %u bytes.\n"
               "\n"
               "example:\n"
               "  i2c send 8\n",
               (unsigned)I2C_TEST_BUF_LEN);
    } else if (strcmp(topic, "recv") == 0) {
        printf("usage: i2c recv <count>\n"
               "\n"
               "  Debug helper: receive <count> raw bytes on the current interface.\n"
               "  Works in both master and slave modes. Max %u bytes.\n"
               "\n"
               "example:\n"
               "  i2c recv 16\n",
               (unsigned)I2C_TEST_BUF_LEN);
    } else {
        printf("unknown help topic: %s\n", topic);
    }

    return 0;
}

/* ---------- init ---------- */
static int _initCmd(int argc, char **argv)
{
    uint8_t i2cIntf;

    if (argc != 2) {
        printf("usage: i2c init <intf>\n");
        return 0;
    }

    i2cIntf = (uint8_t)strtoul(argv[1], NULL, 10);
    (void)_init_i2c_intf(i2cIntf);
    return 0;
}

/* ---------- deinit ---------- */
static int _deinitCmd(int argc, char **argv)
{
    uint8_t i2cIntf;

    if (argc != 2) {
        printf("usage: i2c deinit <intf>\n");
        return 0;
    }

    i2cIntf = (uint8_t)strtoul(argv[1], NULL, 10);
    if (i2cIntf > 1) {
        printf("intf must be 0 or 1\n");
        return 0;
    }
    if (!g_intf_open[i2cIntf]) {
        printf("I2C %u is not initialized\n", i2cIntf);
        return 0;
    }

    (void)wise_i2c_unregister_event_callback(i2cIntf);
    (void)wise_i2c_close(i2cIntf);
    g_intf_open[i2cIntf] = false;
    g_cfg_valid[i2cIntf] = false;
    _set_default_cfg(i2cIntf);

    if (g_current_i2c_valid && g_current_i2c_intf == i2cIntf) {
        g_current_i2c_valid = false;
    }
    i2cInitOK = false;
    hI2cCmd = false;
    i2cCmd = 0;

    printf("I2C %u deinitialized\n", i2cIntf);
    return 0;
}

/* ---------- config ---------- */
static int _configCmd(int argc, char **argv)
{
    uint8_t i2cIntf;
    WISE_I2C_CONF_T cfg;
    bool role_seen = false;
    bool own_addr_seen = false;

    if (_get_current_i2c_intf(&i2cIntf) != 0) {
        return 0;
    }
    if (_require_open_i2c(i2cIntf) != 0) {
        return 0;
    }
    if (argc < 2) {
        printf("usage: i2c config -m [-f <hz>] [-d] [-10]\n"
               "       i2c config -s <own_addr> [-f <hz>] [-d] [-10]\n");
        return 0;
    }

    cfg = g_cfg_shadow[i2cIntf];
    cfg.i2c_idx = i2cIntf;
    cfg.i2cEn = I2C_ENABLE;

    for (int i = 1; i < argc; ++i) {
        const char *arg = argv[i];

        if (strcmp(arg, "-m") == 0) {
            cfg.role = I2C_MASTER;
            cfg.dir = 0;
            cfg.target_address = 0x01;
            role_seen = true;
        } else if (strcmp(arg, "-s") == 0) {
            cfg.role = I2C_SLAVE;
            cfg.dir = 1;
            role_seen = true;
            if (i + 1 < argc && argv[i + 1][0] != '-') {
                uint32_t value = 0;
                if (!parse_u32_dec_hex(argv[++i], &value)) {
                    printf("invalid own_addr: %s\n", argv[i]);
                    return 0;
                }
                cfg.target_address = (uint16_t)value;
                own_addr_seen = true;
            }
        } else if (strcmp(arg, "-f") == 0) {
            if (i + 1 >= argc) {
                printf("-f requires a frequency value\n");
                return 0;
            }
            if (_parse_bus_hz(argv[++i], &cfg.bus_hz) != 0) {
                printf("invalid freq: %s\n", argv[i]);
                return 0;
            }
            cfg.speedMode = _timing_profile_from_bus_hz(cfg.bus_hz);
        } else if (strcmp(arg, "-d") == 0) {
            cfg.dmaEn = DMA_TX_EN | DMA_RX_EN;
        } else if (strcmp(arg, "-10") == 0) {
            cfg.addressing = I2C_ADDR_10_BITS;
        } else {
            printf("unknown option: %s\n", arg);
            return 0;
        }
    }

    if (!role_seen) {
        printf("config requires -m (master) or -s <addr> (slave)\n");
        return 0;
    }
    if (cfg.role == I2C_SLAVE && !own_addr_seen) {
        printf("slave config requires own address: -s <addr>\n");
        return 0;
    }
    if (cfg.addressing == I2C_ADDR_7_BITS && cfg.target_address > 0x7F) {
        printf("addr 0x%X out of range for 7-bit\n", cfg.target_address);
        return 0;
    }
    if (cfg.addressing == I2C_ADDR_10_BITS && cfg.target_address > 0x3FF) {
        printf("addr 0x%X out of range for 10-bit\n", cfg.target_address);
        return 0;
    }

    if (wise_i2c_config(i2cIntf, &cfg) == WISE_FAIL) {
        printf("I2C %u config failed\n", i2cIntf);
        return 0;
    }

    g_cfg_shadow[i2cIntf] = cfg;
    g_cfg_valid[i2cIntf] = true;
    _sync_shadow_effective_hz(i2cIntf);

    if (cfg.role == I2C_SLAVE) {
        _slave_demo_reset(i2cIntf);
        i2cInitOK = true;
        hI2cCmd = false;
        i2cCmd = 0;
    }

    printf("I2C %u configured: role=%s, target=%u Hz, actual=%u Hz, addr_bits=%s, own_addr=0x%X, dma=%s\n",
           i2cIntf,
           cfg.role == I2C_MASTER ? "master" : "slave",
           (unsigned)cfg.bus_hz,
           (unsigned)g_cfg_shadow[i2cIntf].actual_bus_hz,
           cfg.addressing == I2C_ADDR_10_BITS ? "10" : "7",
           cfg.target_address,
           cfg.dmaEn ? "on" : "off");
    return 0;
}

/* ---------- scan ---------- */
static int _scanCmd(int argc, char **argv)
{
    uint8_t i2cIntf;

    if (argc > 2) {
        printf("usage: i2c scan [intf]\n");
        return 0;
    }
    if (_get_effective_i2c_intf(argc, argv, 1, &i2cIntf) != 0) {
        return 0;
    }
    if (_require_master_config(i2cIntf) != 0) {
        return 0;
    }

    printf("Scanning I2C%d ...\n", i2cIntf);
    printf("     0  1  2  3  4  5  6  7  8  9  A  B  C  D  E  F\n");

    int found = 0;

    for (uint8_t row = 0; row < 0x80; row += 0x10) {
        printf("%02X:", row);

        for (uint8_t col = 0; col < 0x10; col++) {
            uint8_t addr = row | col;

            /* Skip reserved addresses: 0x00-0x02 and 0x78-0x7F */
            if (addr < 0x03 || addr > 0x77) {
                printf("   ");
                continue;
            }

            if (wise_i2c_probe(i2cIntf, addr, I2C_SCAN_WAIT_MAX) == WISE_SUCCESS) {
                printf(" %02X", addr);
                found++;
            } else {
                printf(" --");
            }
        }
        printf("\n");
    }

    printf("%d device(s) found on I2C%d\n", found, i2cIntf);
    return 0;
}

/* ---------- status ---------- */
static int _statusCmd(int argc, char **argv)
{
    int start = 0;
    int end = 2;

    if (argc == 2) {
        start = (int)strtoul(argv[1], NULL, 10);
        end = start + 1;
        if (start < 0 || start > 1) {
            printf("intf must be 0 or 1\n");
            return 0;
        }
    } else if (argc > 2) {
        printf("usage: i2c status [intf]\n");
        return 0;
    }

    if (g_current_i2c_valid) {
        printf("current_intf: %u\n", g_current_i2c_intf);
    } else {
        printf("current_intf: (none)\n");
    }

    for (int i = start; i < end; i++) {
        if (!g_intf_open[i]) {
            printf("I2C%d: not initialized\n", i);
        } else if (!g_cfg_valid[i]) {
            printf("I2C%d: initialized, current=%s, not configured\n",
                   i, (g_current_i2c_valid && g_current_i2c_intf == (uint8_t)i) ? "yes" : "no");
        } else {
            WISE_I2C_CONF_T *c = &g_cfg_shadow[i];
            printf("I2C%d: initialized, current=%s, role=%s, %s timing, target=%u Hz, actual=%u Hz, %s-bit, own_addr=0x%X, DMA=%s\n",
                   i,
                   (g_current_i2c_valid && g_current_i2c_intf == (uint8_t)i) ? "yes" : "no",
                   c->role == I2C_MASTER ? "master" : "slave",
                   _timing_profile_str(c->speedMode),
                   (unsigned)c->bus_hz,
                   (unsigned)c->actual_bus_hz,
                   c->addressing == I2C_ADDR_10_BITS ?  "10" : "7",
                   c->target_address,
                   c->dmaEn ? "on" : "off");
        }
    }
    return 0;
}

/* ---------- freq ---------- */
static int _freqCmd(int argc, char **argv)
{
    uint8_t i2cIntf;
    uint32_t bus_hz;

    if (argc == 2) {
        if (_get_current_i2c_intf(&i2cIntf) != 0 || !parse_u32_dec_hex(argv[1], &bus_hz)) {
            printf("usage: i2c freq <hz>\n   or: i2c freq <intf> <hz>\n");
            return 0;
        }
    } else if (argc == 3) {
        i2cIntf = (uint8_t)strtoul(argv[1], NULL, 10);
        if (i2cIntf > 1 || !parse_u32_dec_hex(argv[2], &bus_hz)) {
            printf("usage: i2c freq <hz>\n   or: i2c freq <intf> <hz>\n");
            return 0;
        }
    } else {
        printf("usage: i2c freq <hz>\n   or: i2c freq <intf> <hz>\n");
        return 0;
    }

    if (_require_configured_i2c(i2cIntf) != 0) {
        return 0;
    }

    if (wise_i2c_set_timing_profile(i2cIntf, bus_hz) != WISE_SUCCESS) {
        printf("I2C %d set timing profile failed (hz=%u)\n", i2cIntf, (unsigned)bus_hz);
        return 0;
    }

    g_cfg_shadow[i2cIntf].bus_hz = bus_hz;
    g_cfg_shadow[i2cIntf].speedMode = _timing_profile_from_bus_hz(bus_hz);
    _sync_shadow_effective_hz(i2cIntf);

    if (g_cfg_shadow[i2cIntf].role == I2C_MASTER) {
        printf("I2C %d master bus frequency set to %u Hz\n", i2cIntf, (unsigned)bus_hz);
    } else {
        printf("I2C %d slave timing profile set for %u Hz bus\n", i2cIntf, (unsigned)bus_hz);
    }
    return 0;
}

/* ---------- read (one-liner) ---------- */
static int _readCmd(int argc, char **argv)
{
    uint8_t i2cIntf;

    if (_get_current_i2c_intf(&i2cIntf) != 0) {
        return 0;
    }
    if (argc < 4 || argc > 5) {
        printf("usage: i2c read <addr> <reg> <count> [reg_len]\n"
               "  addr     : target address (hex)\n"
               "  reg      : register address (hex/dec)\n"
               "  count    : bytes to read\n"
               "  reg_len  : register address length in bytes (default=1, max=4)\n"
                "\n"
               "example: i2c read 0x50 0x00 16\n"
               "         i2c read 0x50 0x0000 16 2\n");
        return 0;
    }

    uint32_t addr_u32, reg_u32, count_u32;
    uint8_t  reg_len = 1;

    if (!parse_u32_dec_hex(argv[1], &addr_u32) ||
        !parse_u32_dec_hex(argv[2], &reg_u32) ||
        !parse_u32_dec_hex(argv[3], &count_u32)) {
        printf("invalid arguments\n");
        return 0;
    }
    if (argc == 5) {
        reg_len = (uint8_t)strtoul(argv[4], NULL, 10);
    }
    if (reg_len == 0 || reg_len > 4) {
        printf("reg_len must be 1..4\n");
        return 0;
    }
    if (count_u32 == 0 || count_u32 > I2C_TEST_BUF_LEN) {
        printf("count must be 1..%u\n", (unsigned)I2C_TEST_BUF_LEN);
        return 0;
    }
    if (addr_u32 > 0x7F) {
        printf("addr out of range for 7-bit (max 0x7F)\n");
        return 0;
    }

    if (_require_master_config(i2cIntf) != 0) {
        return 0;
    }
    if (wise_i2c_probe(i2cIntf, (uint16_t)addr_u32, 5) != WISE_SUCCESS) {
        printf("I2C %d no ACK from addr 0x%X\n", i2cIntf, (unsigned)addr_u32);
        return 0;
    }
    wise_tick_delay_ms(10);

    /* Reconfigure target address if needed */
    WISE_I2C_CONF_T cfg = g_cfg_shadow[i2cIntf];
    cfg.target_address  = (uint16_t)addr_u32;
    cfg.dir             = 0;
    if (wise_i2c_config(i2cIntf, &cfg) == WISE_FAIL) {
        printf("I2C %d config failed\n", i2cIntf);
        return 0;
    }

    int32_t rc = wise_i2c_mem_read(i2cIntf, (uint16_t)addr_u32,
                                   reg_u32, reg_len,
                                   recvArray, (uint16_t)count_u32,
                                   1000);
    if (rc < 0) {
        printf("I2C %d read failed (addr=0x%X, reg=0x%X)\n",
               i2cIntf, (unsigned)addr_u32, (unsigned)reg_u32);
        return 0;
    }

    printf("I2C %d read (addr=0x%X, reg=0x%X, reg_len=%u, count=%u):\n",
           i2cIntf, (unsigned)addr_u32, (unsigned)reg_u32,
           (unsigned)reg_len, (unsigned)count_u32);
    _print_hexdump(recvArray, count_u32, 16);
    return 0;
}

/* ---------- write (one-liner) ---------- */
static int _writeCmd(int argc, char **argv)
{
    uint8_t i2cIntf;

    if (_get_current_i2c_intf(&i2cIntf) != 0) {
        return 0;
    }

    /* i2c write <addr> <reg> <data...>
     * Last arg may be --reglen=N to set register address length
     * argv[0]=addr, argv[1]=reg, argv[2..]=data
     */
    if (argc < 4) {
        printf("usage: i2c write <addr> <reg> <data...> [--reglen=N]\n"
               "  addr     : target address (hex)\n"
               "  reg      : register address (hex/dec)\n"
               "  data     : bytes to write (hex/dec)\n"
               "  --reglen : register address length (default=1, max=4)\n"
                "\n"
               "example: i2c write 0x50 0x00 0xAA 0xBB\n"
               "         i2c write 0x50 0x0100 0xAA --reglen=2\n");
        return 0;
    }

    uint32_t addr_u32, reg_u32;
    uint8_t  reg_len = 1;
    int      data_end = argc;

    if (!parse_u32_dec_hex(argv[1], &addr_u32) ||
        !parse_u32_dec_hex(argv[2], &reg_u32)) {
        printf("invalid arguments\n");
        return 0;
    }

    /* Check if last arg is --reglen=N */
    if (argc > 3 && strncmp(argv[argc - 1], "--reglen=", 9) == 0) {
        reg_len = (uint8_t)strtoul(argv[argc - 1] + 9, NULL, 10);
        data_end = argc - 1;
    }

    if (reg_len == 0 || reg_len > 4) {
        printf("reg_len must be 1..4\n");
        return 0;
    }
    if (addr_u32 > 0x7F) {
        printf("addr out of range for 7-bit (max 0x7F)\n");
        return 0;
    }

    uint32_t data_len = 0;
    if (_parse_bytes_list(3, data_end, argv, testArray, &data_len, I2C_TEST_BUF_LEN) != 0) {
        printf("parse data failed (accept DEC or 0xHEX)\n");
        return 0;
    }
    if (data_len == 0) {
        printf("no data to write\n");
        return 0;
    }

    if (_require_master_config(i2cIntf) != 0) {
        return 0;
    }
    if (wise_i2c_probe(i2cIntf, (uint16_t)addr_u32, 5) != WISE_SUCCESS) {
        printf("I2C %d no ACK from addr 0x%X\n", i2cIntf, (unsigned)addr_u32);
        return 0;
    }
    wise_tick_delay_ms(10);

    /* Reconfigure target address if needed */
    WISE_I2C_CONF_T cfg = g_cfg_shadow[i2cIntf];
    cfg.target_address  = (uint16_t)addr_u32;
    cfg.dir             = 1;
    if (wise_i2c_config(i2cIntf, &cfg) == WISE_FAIL) {
        printf("I2C %d config failed\n", i2cIntf);
        return 0;
    }

    int32_t rc = wise_i2c_mem_write(i2cIntf, (uint16_t)addr_u32,
                                    reg_u32, reg_len,
                                    testArray, (uint16_t)data_len,
                                    1000);
    if (rc < 0) {
        printf("I2C %d write failed (addr=0x%X, reg=0x%X)\n",
               i2cIntf, (unsigned)addr_u32, (unsigned)reg_u32);
        return 0;
    }

    printf("I2C %d write OK (addr=0x%X, reg=0x%X, reg_len=%u, data_len=%u)\n",
           i2cIntf, (unsigned)addr_u32, (unsigned)reg_u32,
           (unsigned)reg_len, (unsigned)data_len);
    _print_hexdump(testArray, data_len, 16);
    return 0;
}

/* ---------- readraw ---------- */
static int _readRawCmd(int argc, char **argv)
{
    uint8_t i2cIntf;
    uint32_t addr_u32;
    uint32_t nbytes_u32;

    if (_get_current_i2c_intf(&i2cIntf) != 0) {
        return 0;
    }
    if (argc != 3) {
        printf("usage: i2c readraw <addr> <count>\n");
        return 0;
    }
    if (!parse_u32_dec_hex(argv[1], &addr_u32) ||
        !parse_u32_dec_hex(argv[2], &nbytes_u32)) {
        printf("usage: i2c readraw <addr> <count>\n");
        return 0;
    }
    if (_require_master_config(i2cIntf) != 0) {
        return 0;
    }
    if (nbytes_u32 == 0 || nbytes_u32 > I2C_TEST_BUF_LEN) {
        printf("count must be 1..%u\n", (unsigned)I2C_TEST_BUF_LEN);
        return 0;
    }
    if (g_cfg_shadow[i2cIntf].addressing == I2C_ADDR_10_BITS) {
        if (addr_u32 > 0x3FF) {
            printf("addr out of range for 10-bit\n");
            return 0;
        }
    } else if (addr_u32 > 0x7F) {
        printf("addr out of range for 7-bit\n");
        return 0;
    }
    if (wise_i2c_probe(i2cIntf, (uint16_t)addr_u32, 5) != WISE_SUCCESS) {
        printf("I2C %d no ACK from addr 0x%X\n", i2cIntf, (unsigned)addr_u32);
        return 0;
    }
    wise_tick_delay_ms(10);

    WISE_I2C_CONF_T cfg = g_cfg_shadow[i2cIntf];
    cfg.target_address = (uint16_t)addr_u32;
    cfg.dir = 0;
    if (wise_i2c_config(i2cIntf, &cfg) == WISE_FAIL) {
        printf("I2C %u config failed (readraw)\n", i2cIntf);
        return 0;
    }

    _i2c_trace_reset(i2cIntf);
    (void)_do_transfer_once(i2cIntf, recvArray, nbytes_u32, false);
    return 0;
}

/* ---------- writeraw ---------- */
static int _writeRawCmd(int argc, char **argv)
{
    uint8_t i2cIntf;
    uint32_t addr_u32;
    uint32_t parsed_len = 0;

    if (_get_current_i2c_intf(&i2cIntf) != 0) {
        return 0;
    }
    if (argc < 3) {
        printf("usage: i2c writeraw <addr> <data...>\n");
        return 0;
    }
    if (!parse_u32_dec_hex(argv[1], &addr_u32)) {
        printf("usage: i2c writeraw <addr> <data...>\n");
        return 0;
    }
    if (_require_master_config(i2cIntf) != 0) {
        return 0;
    }
    if (_parse_bytes_list(2, argc, argv, testArray, &parsed_len, I2C_TEST_BUF_LEN) != 0 || parsed_len == 0) {
        printf("parse data failed\n");
        return 0;
    }
    if (g_cfg_shadow[i2cIntf].addressing == I2C_ADDR_10_BITS) {
        if (addr_u32 > 0x3FF) {
            printf("addr out of range for 10-bit\n");
            return 0;
        }
    } else if (addr_u32 > 0x7F) {
        printf("addr out of range for 7-bit\n");
        return 0;
    }
    if (wise_i2c_probe(i2cIntf, (uint16_t)addr_u32, 5) != WISE_SUCCESS) {
        printf("I2C %d no ACK from addr 0x%X\n", i2cIntf, (unsigned)addr_u32);
        return 0;
    }
    wise_tick_delay_ms(10);

    WISE_I2C_CONF_T cfg = g_cfg_shadow[i2cIntf];
    cfg.target_address = (uint16_t)addr_u32;
    cfg.dir = 1;
    if (wise_i2c_config(i2cIntf, &cfg) == WISE_FAIL) {
        printf("I2C %u config failed (writeraw)\n", i2cIntf);
        return 0;
    }

    _i2c_trace_reset(i2cIntf);
    (void)_do_transfer_once(i2cIntf, testArray, parsed_len, true);
    return 0;
}

/* ---------- send ---------- */
static int _sendCmd(int argc, char **argv)
{
    uint8_t i2cIntf;

    if (_get_current_i2c_intf(&i2cIntf) != 0) {
        return 0;
    }
    if (argc != 2) {
        printf("usage: i2c send <count(DEC/0xHEX)>\n");
        return 0;
    }

    uint32_t dataCnt;
    if (!parse_u32_dec_hex(argv[1], &dataCnt)) {
        printf("usage: i2c send <count>\n");
        return 0;
    }
    if (_require_configured_i2c(i2cIntf) != 0) {
        return 0;
    }
    if (dataCnt > I2C_TEST_BUF_LEN) {
        dataCnt = I2C_TEST_BUF_LEN;
    }

    for (uint32_t i = 0; i < sizeof(testArray); i++) {
        testArray[i] = (uint8_t)i;
    }
    (void)_do_transfer_once(i2cIntf, testArray, dataCnt, true);
    return 0;
}

/* ---------- recv ---------- */
static int _recvCmd(int argc, char **argv)
{
    uint8_t i2cIntf;

    if (_get_current_i2c_intf(&i2cIntf) != 0) {
        return 0;
    }
    if (argc != 2) {
        printf("usage: i2c recv <count(DEC/0xHEX)>\n");
        return 0;
    }

    uint32_t dataCnt;
    if (!parse_u32_dec_hex(argv[1], &dataCnt)) {
        printf("usage: i2c recv <count>\n");
        return 0;
    }
    if (_require_configured_i2c(i2cIntf) != 0) {
        return 0;
    }
    if (dataCnt > I2C_TEST_BUF_LEN) {
        dataCnt = I2C_TEST_BUF_LEN;
    }

    (void)_do_transfer_once(i2cIntf, recvArray, dataCnt, false);
    return 0;
}

/* ---------- listen ---------- */
static int _slaveListenCmd(int argc, char **argv)
{
    uint8_t i2cIntf;

    if (_get_current_i2c_intf(&i2cIntf) != 0) {
        return 0;
    }
    if (argc != 1) {
        printf("usage: i2c listen\n");
        return 0;
    }
    if (_require_configured_i2c(i2cIntf) != 0) {
        return 0;
    }
    if (g_cfg_shadow[i2cIntf].role != I2C_SLAVE) {
        printf("I2C %u is not in slave mode. Use 'i2c config -s <addr>' first.\n", i2cIntf);
        return 0;
    }

    _i2c_trace_reset(i2cIntf);
    wise_i2c_slave_set_timeout(i2cIntf, I2C_SLAVE_WATCHDOG_MS);
    if (_arm_i2c_receive(i2cIntf, recvArray, I2C_TEST_BUF_LEN) == WISE_FAIL) {
        printf("I2C %d reception failed\n", i2cIntf);
        _i2c_trace_dump(i2cIntf, "listen-arm-fail");
        return 0;
    }

    printf("I2C %d reception start\n", i2cIntf);
    printf("Slave Listening ...\n");
    printf("[Info] Press Ctrl+C to leave slave listen mode.\n");

    i2c_slave_cmd_handler = 1;

    while (i2c_slave_cmd_handler) {
        /* Watchdog: auto-recover if bus gets stuck after ADDRESS_HIT */
        if (wise_i2c_slave_proc(i2cIntf) == 1) {
            printf("[I2C%u] watchdog recovery — re-arming\n", i2cIntf);
            i2c_transfer_addr_hit_status = WISE_FAIL;
            i2c_transfer_end_status      = WISE_FAIL;
            if (_arm_i2c_receive(i2cIntf, recvArray, I2C_TEST_BUF_LEN) == WISE_FAIL) {
                printf("I2C %d reception failed\n", i2cIntf);
                break;
            }
            printf("Slave Listening ...\n");
            continue;
        }

        uint8_t current_count = _wait_transfer_and_get_count(i2cIntf);
        if (!i2c_slave_cmd_handler) {
            break;
        }

        if (current_count == 0) {
            _i2c_trace_dump(i2cIntf, "listen-empty");
            if (g_slave_demo_tx_valid[i2cIntf]) {
                uint16_t tlen = g_slave_demo_tx_len[i2cIntf];
                uint16_t preview = (tlen > 16u) ? 16u : tlen;
                printf("[I2CDEMO] prepared reg=0x%02X len=%u\n",
                       (unsigned)g_slave_demo_tx_reg[i2cIntf],
                       (unsigned)tlen);
                _print_hexdump(g_slave_demo_tx_buf[i2cIntf], preview, 16);
                if (tlen > 16u) {
                    printf("  ... (%u more bytes)\n", (unsigned)(tlen - 16u));
                }
            }
            if (_arm_i2c_receive(i2cIntf, recvArray, I2C_TEST_BUF_LEN) == WISE_FAIL) {
                printf("I2C %d reception failed\n", i2cIntf);
                _i2c_trace_dump(i2cIntf, "listen-rearm-fail");
                break;
            }
            printf("I2C %d reception start\n", i2cIntf);
            printf("Slave Listening ...\n");
            continue;
        }

        if (_wait_for_transfer_done() != 0) {
            printf("[I2C%u] transfer done timeout — re-arming\n", i2cIntf);
            _i2c_trace_dump(i2cIntf, "listen-wait-fail");
            if (_arm_i2c_receive(i2cIntf, recvArray, I2C_TEST_BUF_LEN) == WISE_FAIL) {
                printf("I2C %d reception failed\n", i2cIntf);
                break;
            }
            printf("Slave Listening ...\n");
            continue;
        }

        _i2c_trace_dump(i2cIntf, "listen-done");
        _slave_demo_commit_write(i2cIntf, recvArray, current_count);
        _print_hexdump(recvArray, current_count, 16);
        printf("I2C %d receive complete\n", i2cIntf);

        /* Keep listen mode active even for 1-byte transactions such as bus probes. */
        if (current_count == 1) {
            hI2cCmd = true;
            i2cCmd  = recvArray[0];
        }

        if (_arm_i2c_receive(i2cIntf, recvArray, I2C_TEST_BUF_LEN) == WISE_FAIL) {
            printf("I2C %d reception failed\n", i2cIntf);
            _i2c_trace_dump(i2cIntf, "listen-rearm-fail");
            break;
        }
        _i2c_trace_reset(i2cIntf);
        printf("I2C %d reception start\n", i2cIntf);
        printf("Slave Listening ...\n");
    }

    printf("Exit slave listen mode.\n");
    return 0;
}

/* ---------- slave9006: fixed slave 0x38, reply 0x9006 to cmd 0x05 ---------- */

#define S9006_SLAVE_ADDR   0x38
#define S9006_CMD_ID       0x05
#define S9006_RESP_BYTES   {0x00, 0x00, 0x90, 0x06}
#define S9006_RESP_LEN     4

static volatile uint8_t s9006_xfer_done_count = 0;

static void _s9006_event_cb(uint8_t i2c_channel, uint32_t i2c_event, void *context)
{
    (void)context;
    (void)i2c_channel;
    if (i2c_event == WISE_I2C_EVENT_TRANSFER_DONE) {
        s9006_xfer_done_count++;
    }
    if (i2c_event == WISE_I2C_EVENT_ADDRESS_HIT) {
        i2c_transfer_addr_hit_status = WISE_SUCCESS;
    }
}

static int _slave9006Cmd(int argc, char **argv)
{
    uint8_t i2cIntf;
    (void)argc;
    (void)argv;

    if (_get_current_i2c_intf(&i2cIntf) != 0) {
        return 0;
    }
    if (_require_open_i2c(i2cIntf) != 0) {
        return 0;
    }

    /* Auto-configure as slave 0x38 */
    WISE_I2C_CONF_T cfg = {0};
    cfg.i2c_idx        = i2cIntf;
    cfg.i2cEn          = I2C_ENABLE;
    cfg.role           = I2C_SLAVE;
    cfg.dir            = 0;
    cfg.addressing     = I2C_ADDR_7_BITS;
    cfg.target_address = S9006_SLAVE_ADDR;
    cfg.bus_hz         = 100000;
    cfg.speedMode      = 0;
    cfg.dmaEn          = 0;

    if (wise_i2c_config(i2cIntf, &cfg) == WISE_FAIL) {
        printf("I2C %u config failed\n", i2cIntf);
        return 0;
    }
    g_cfg_shadow[i2cIntf] = cfg;
    g_cfg_valid[i2cIntf]  = true;

    wise_i2c_register_event_callback(i2cIntf, _s9006_event_cb, NULL);
    wise_i2c_slave_set_timeout(i2cIntf, I2C_SLAVE_WATCHDOG_MS);

    /* Prepare fixed TX response: 0x00 0x00 0x90 0x06 */
    static uint8_t s9006_tx[] = S9006_RESP_BYTES;
    static uint8_t s9006_rx[I2C_TEST_BUF_LEN];

    wise_i2c_slave_set_tx_buf(i2cIntf, s9006_tx, S9006_RESP_LEN);

    i2c_transfer_addr_hit_status = WISE_FAIL;
    s9006_xfer_done_count        = 0;
    wise_i2c_slave_arm_rx(i2cIntf, s9006_rx, sizeof(s9006_rx));

    printf("I2C%u slave9006: addr=0x%02X, cmd=0x%02X -> reply [%02X %02X %02X %02X]\n",
           i2cIntf, S9006_SLAVE_ADDR, S9006_CMD_ID,
           s9006_tx[0], s9006_tx[1], s9006_tx[2], s9006_tx[3]);
    printf("Listening ... (Ctrl+C to exit)\n");

    i2c_slave_cmd_handler = 1;

    while (i2c_slave_cmd_handler) {
        /* Watchdog recovery */
        if (wise_i2c_slave_proc(i2cIntf) == 1) {
            printf("[slave9006] watchdog recovery\n");
            i2c_transfer_addr_hit_status = WISE_FAIL;
            s9006_xfer_done_count        = 0;
            wise_i2c_slave_set_tx_buf(i2cIntf, s9006_tx, S9006_RESP_LEN);
            wise_i2c_slave_arm_rx(i2cIntf, s9006_rx, sizeof(s9006_rx));
            continue;
        }

        /* Wait for address hit */
        if (i2c_transfer_addr_hit_status != WISE_SUCCESS) {
            if (shell_poll_break()) {
                i2c_slave_cmd_handler = 0;
                break;
            }
            continue;
        }

        /*
         * Sr transaction fires 2 TRANSFER_DONE events:
         *   1st = write-phase CMPL (master sent cmd byte)
         *   2nd = read-phase CMPL  (slave finished sending response)
         * We must wait for BOTH before re-arming, otherwise
         * wise_i2c_slave_arm_rx() would switch direction mid-TX and
         * corrupt the ongoing slave response.
         */
        uint32_t start = wise_tick_get_counter();
        while (s9006_xfer_done_count < 2) {
            if ((wise_tick_get_counter() - start) >= MS_TO_CLK(I2C_XFER_DONE_TIMEOUT_MS)) {
                printf("[slave9006] transfer timeout (done_count=%u)\n",
                       s9006_xfer_done_count);
                break;
            }
            __NOP();
        }

        uint8_t rx_count = wise_i2c_slave_get_rx_count(i2cIntf);

        if (rx_count > 0) {
            printf("[slave9006] RX(%u):", rx_count);
            for (uint8_t i = 0; i < rx_count; i++) {
                printf(" %02X", s9006_rx[i]);
            }
            if (rx_count >= 1 && s9006_rx[0] == S9006_CMD_ID) {
                printf("  -> matched cmd 0x%02X, TX [%02X %02X %02X %02X]",
                       S9006_CMD_ID, s9006_tx[0], s9006_tx[1], s9006_tx[2], s9006_tx[3]);
            }
            printf("\n");
        } else {
            printf("[slave9006] TX done (master read)\n");
        }

        /* Re-arm for next Sr transaction */
        i2c_transfer_addr_hit_status = WISE_FAIL;
        s9006_xfer_done_count        = 0;
        wise_i2c_slave_set_tx_buf(i2cIntf, s9006_tx, S9006_RESP_LEN);
        wise_i2c_slave_arm_rx(i2cIntf, s9006_rx, sizeof(s9006_rx));
    }

    printf("Exit slave9006 mode.\n");
    return 0;
}

#endif /* SHELL_I2C */
