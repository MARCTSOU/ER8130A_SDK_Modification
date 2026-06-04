/*
 * Copyright (C) 2025 Elite Semiconductor Microelectronics Technology Inc
 * All rights reserved.
 *
 */

#include "es_platform_components.h"
#if SHELL_UART
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "shell_utils.h"
#include "wise_shell_v2/src/shell.h"
#include "api/wise_uart_api.h"
#include "api/wise_gpio_api.h"
#include "hal_intf_uart.h"

/* ================== Config ================== */
#define UART_TEST_BUF_LEN 256

/* ================== Globals ================== */
static uint8_t uart_init_flag = 0;
static uint8_t uart_test_buf[UART_TEST_BUF_LEN] __attribute__((aligned(4)));

typedef struct {
    WISE_UART_CFG_T cfg;
    uint8_t tx_pin;
    uint8_t rx_pin;
    uint8_t flow_control;
    uint8_t rts_pin;
    uint8_t cts_pin;
} uart_shadow_t;

static uart_shadow_t uart_shadow[CHIP_UART_CHANNEL_NUM];

#if (defined CHIP_HAS_DMA) && (defined CHIP_DMA_SUPPORT_PERIPHERAL)
#ifdef CHIP_DMA_BUFFER_SECTION
STATIC_DMA uint8_t uart_dma_test_buf[UART_TEST_BUF_LEN];
#else
static uint8_t uart_dma_test_buf[UART_TEST_BUF_LEN] __attribute__((aligned(4)));
#endif
#endif

/* ================== Prototypes ================== */
static int _uart_help_cmd(int argc, char **argv);
static int _uart_init_cmd(int argc, char **argv);
static int _uart_deinit_cmd(int argc, char **argv);
static int _uart_config_cmd(int argc, char **argv);
static int _uart_status_cmd(int argc, char **argv);
static int _uart_write_char_cmd(int argc, char **argv);
static int _uart_read_char_cmd(int argc, char **argv);
static int _uart_write_cmd(int argc, char **argv);
static int _uart_read_cmd(int argc, char **argv);
static int _uart_write_str_cmd(int argc, char **argv);
static int _uart_dma_burst_cmd(int argc, char **argv);
static int _uart_loopback_cmd(int argc, char **argv);

static const shell_command_t uart_subcmds[] = {
    SHELL_CMD(help, _uart_help_cmd, "Show help and quick-start examples"),
    SHELL_CMD(init, _uart_init_cmd, "init UART channel: uart init [ch] [tx] [rx] [baud]"),
    SHELL_CMD(deinit, _uart_deinit_cmd, "deinit UART channel: uart deinit [ch]"),
    SHELL_CMD(config, _uart_config_cmd, "config UART: uart config [ch] [-b baud] [-d 5|6|7|8] ..."),
    SHELL_CMD(status, _uart_status_cmd, "show UART channel status"),
    SHELL_CMD(write_char, _uart_write_char_cmd, "write single byte (polling): uart write_char [ch] [byte]"),
    SHELL_CMD(read_char, _uart_read_char_cmd, "read single byte (polling): uart read_char [ch]"),
    SHELL_CMD(write, _uart_write_cmd, "write N bytes pattern: uart write [ch] [len]"),
    SHELL_CMD(read, _uart_read_cmd, "read N bytes: uart read [ch] [len]"),
    SHELL_CMD(write_str, _uart_write_str_cmd, "write hex bytes: uart write_str [ch] [byte...]"),
    SHELL_CMD(dma_burst, _uart_dma_burst_cmd, "rapid DMA writes: uart dma_burst [ch] [len] [count]"),
    SHELL_CMD(loopback, _uart_loopback_cmd, "write then read (TX-RX loopback): uart loopback [ch] [byte]"),
};

SHELL_CMD_GROUP_AUTO(uart, uart_subcmds, "UART test commands");

/* ================== Utilities ================== */
static int _check_uart_channel(const char *arg)
{
    long ch = strtol(arg, NULL, 10);
    if (ch < 0 || ch >= CHIP_UART_CHANNEL_NUM) {
        printf("invalid channel %ld (0~%d)\n", ch, CHIP_UART_CHANNEL_NUM - 1);
        return -1;
    }
#ifdef STDIO_UART_PORT
    if (ch == STDIO_UART_PORT) {
        printf("UART %ld is reserved for console (shell)\n", ch);
        return -1;
    }
#endif
    return (int)ch;
}

static int _check_uart_inited(int ch)
{
    if (!(uart_init_flag & (1 << ch))) {
        printf("uart %d not initialized, run 'uart init %d' first\n", ch, ch);
        return -1;
    }
    return 0;
}

/* ================== Utilities (hexdump) ================== */
static void _uart_hexdump(const uint8_t *buf, uint32_t len)
{
    if (!buf || len == 0) {
        printf("(no data)\n");
        return;
    }
    for (uint32_t off = 0; off < len; off += 16) {
        uint32_t line = (len - off > 16) ? 16 : (len - off);
        printf("%04X: ", (unsigned)off);
        for (uint32_t i = 0; i < line; i++) {
            printf("%02X ", buf[off + i]);
        }
        printf("\n");
    }
}

/* ================== Commands ================== */

/*
 * uart help [cmd]
 */
static int _uart_help_cmd(int argc, char **argv)
{
    const char *topic = (argc >= 2) ? argv[1] : NULL;

    if (topic == NULL) {
        printf(
        "\n"
        "=== UART Help ===\n"
        "\n"
        "Quick start:\n"
        "  uart init 1 2 3 115200       # init UART1, TX=pin2, RX=pin3, 115200\n"
        "  uart status                  # show all channel status (with PIO pins)\n"
        "  uart config 1 -b 9600        # change baud to 9600\n"
        "  uart config 1 -p even -s 2   # change parity and stop bits\n"
        "  uart config 1 -fc 4 5        # enable CTS/RTS, RTS=pin4 CTS=pin5\n"
        "  uart config 1 -fc off        # disable flow control\n"
        "  uart write_char 1 0x41       # send 'A' on UART1\n"
        "  uart read_char 1             # read one byte from UART1\n"
        "  uart write_str 1 0x48 0x49   # send \"HI\" on UART1\n"
        "  uart read 1 16               # read up to 16 bytes from UART1\n"
        "  uart write 1 10              # send 10-byte pattern (0x01..0x0A)\n"
        "  uart loopback 1 0x55         # TX-RX loopback test (needs wiring)\n"
        "  uart deinit 1                # deinit UART1\n"
        "\n"
        "Commands:\n"
        "  help                         Show this help\n"
        "  init <ch> <tx> <rx> [baud]   Initialize UART channel with PIO pins\n"
        "  deinit <ch>                  Deinitialize and release UART channel\n"
        "  config <ch> [-b] [-d] ...    Reconfigure baud/data/parity/stop/DMA/FC\n"
        "  status [ch]                  Show channel state, config and PIO pins\n"
        "  write_char <ch> <byte>       Write single byte (polling)\n"
        "  read_char <ch>               Read single byte (polling, blocking)\n"
        "  write <ch> <len>             Write N-byte test pattern (0x01..)\n"
        "  read <ch> <len>              Read up to N bytes\n"
        "  write_str <ch> <byte...>     Write arbitrary hex/dec bytes\n"
        "  dma_burst <ch> <len> <count> Rapid DMA writes (needs DMA platform)\n"
        "  loopback <ch> <byte>         TX then RX loopback test\n"
        "\n"
        "Type 'uart help <cmd>' for detailed usage of each command.\n"
        "\n");
        return 0;
    }

    if (strcmp(topic, "init") == 0) {
        printf("usage: uart init <ch> <tx_pin> <rx_pin> [baud]\n"
               "  ch     : 0~%d\n"
               "  tx_pin : PIO pin number for TX\n"
               "  rx_pin : PIO pin number for RX\n"
               "  baud   : baud rate (default 115200)\n"
               "  example: uart init 1 2 3 115200\n", CHIP_UART_CHANNEL_NUM - 1);
    } else if (strcmp(topic, "deinit") == 0) {
        printf("usage: uart deinit <ch>\n"
               "  Disables UART channel and clears init state.\n");
    } else if (strcmp(topic, "config") == 0) {
        printf("usage: uart config <ch> [-b baud] [-d 5|6|7|8] [-p none|odd|even] [-s 1|2]"
#if (defined CHIP_HAS_DMA) && (defined CHIP_DMA_SUPPORT_PERIPHERAL)
               " [-dma]"
#endif
               " [-fc <rts> <cts> | -fc off]\n"
               "  Only supplied options are changed; the rest keep current values.\n"
               "  -fc <rts_pin> <cts_pin> : enable CTS/RTS flow control\n"
               "  -fc off                 : disable flow control\n"
               "  example: uart config 1 -b 9600\n"
               "  example: uart config 1 -fc 4 5\n");
    } else if (strcmp(topic, "status") == 0) {
        printf("usage: uart status [ch]\n"
               "  Without ch: show all channels.\n"
               "  With ch:    show only that channel.\n");
    } else if (strcmp(topic, "write_char") == 0) {
        printf("usage: uart write_char <ch> <byte>\n"
               "  byte: 0x00~0xFF (hex or dec)\n"
               "  example: uart write_char 1 0x41\n");
    } else if (strcmp(topic, "read_char") == 0) {
        printf("usage: uart read_char <ch>\n"
               "  Blocking read of one byte with timeout.\n");
    } else if (strcmp(topic, "write") == 0) {
        printf("usage: uart write <ch> <len>\n"
               "  Sends test pattern 0x01, 0x02, ... up to len bytes.\n");
    } else if (strcmp(topic, "read") == 0) {
        printf("usage: uart read <ch> <len>\n"
               "  Read up to <len> bytes and display as hexdump.\n"
               "  example: uart read 1 32\n");
    } else if (strcmp(topic, "write_str") == 0) {
        printf("usage: uart write_str <ch> <byte1> [byte2] ...\n"
               "  Send arbitrary bytes (hex or dec).\n"
               "  example: uart write_str 1 0x48 0x65 0x6C 0x6C 0x6F\n");
    } else if (strcmp(topic, "dma_burst") == 0) {
        printf("usage: uart dma_burst <ch> <len> <count>\n"
               "  Sends <count> DMA transfers of <len> bytes back-to-back.\n");
    } else if (strcmp(topic, "loopback") == 0) {
        printf("usage: uart loopback <ch> <byte>\n"
               "  Requires external TX-RX loopback wiring.\n");
    } else {
        printf("unknown topic: %s\n", topic);
    }
    return 0;
}

/*
 * uart init [ch] [tx_pin] [rx_pin] [baud]
 *   tx_pin, rx_pin : PIO pin number
 *   baud : default 115200
 */
static int _uart_init_cmd(int argc, char **argv)
{
    if (argc < 4) {
        goto usage;
    }

    int ch = _check_uart_channel(argv[1]);
    if (ch < 0) {
        return 0;
    }

    uint32_t tx_pin = 0, rx_pin = 0;
    if (!parse_u32_dec_hex(argv[2], &tx_pin)) {
        printf("invalid tx_pin\n");
        return 0;
    }
    if (!parse_u32_dec_hex(argv[3], &rx_pin)) {
        printf("invalid rx_pin\n");
        return 0;
    }

    uint32_t baud = 115200;
    if (argc >= 5) {
        if (!parse_u32_dec_hex(argv[4], &baud) || baud == 0) {
            printf("invalid baud rate\n");
            return 0;
        }
    }

    /* PIO pin mapping for UART TX/RX */
    static const uint8_t uart_pio_tx_func[] = {
        MODE_PIO_FUNC_UART0_TX, MODE_PIO_FUNC_UART1_TX, MODE_PIO_FUNC_UART2_TX
    };
    static const uint8_t uart_pio_rx_func[] = {
        MODE_PIO_FUNC_UART0_RX, MODE_PIO_FUNC_UART1_RX, MODE_PIO_FUNC_UART2_RX
    };

    wise_gpio_func_cfg((uint8_t)tx_pin, uart_pio_tx_func[ch]);
    wise_gpio_func_cfg((uint8_t)rx_pin, uart_pio_rx_func[ch]);
    printf("UART %d PIO: TX=pin%lu, RX=pin%lu\n", ch, (unsigned long)tx_pin, (unsigned long)rx_pin);

    wise_uart_init();

    WISE_UART_CFG_T cfg = {
        .baudrate = baud,
        .data     = E_UART_DATA_8_BIT,
        .parity   = E_UART_PARITY_NONE,
        .stop     = E_UART_STOP_1_BIT,
#if (defined CHIP_HAS_DMA) && (defined CHIP_DMA_SUPPORT_PERIPHERAL)
        .dmaEnable = DISABLE,
#endif
    };

    wise_uart_config((uint8_t)ch, &cfg);
    wise_uart_enable((uint8_t)ch, WISE_UART_FLAG_BI_DIR);

    uart_init_flag |= (1 << ch);
    uart_shadow[ch].cfg = cfg;
    uart_shadow[ch].tx_pin = (uint8_t)tx_pin;
    uart_shadow[ch].rx_pin = (uint8_t)rx_pin;
    printf("UART %d init OK, baud=%lu, 8N1, no DMA\n", ch, (unsigned long)baud);
    return 0;

usage:
    printf("usage: uart init [ch] [tx_pin] [rx_pin] [baud]\n");
    printf("  ch     : 0~%d\n", CHIP_UART_CHANNEL_NUM - 1);
    printf("  tx_pin : PIO pin number for TX\n");
    printf("  rx_pin : PIO pin number for RX\n");
    printf("  baud   : default 115200\n");
    printf("  example: uart init 1 2 3 115200\n");
    return 0;
}

/*
 * uart deinit [ch]
 */
static int _uart_deinit_cmd(int argc, char **argv)
{
    if (argc < 2) {
        printf("usage: uart deinit [ch]\n");
        return 0;
    }

    int ch = _check_uart_channel(argv[1]);
    if (ch < 0) {
        return 0;
    }
    if (!(uart_init_flag & (1 << ch))) {
        printf("UART %d is not initialized\n", ch);
        return 0;
    }

    wise_uart_enable((uint8_t)ch, WISE_UART_FLAG_NONE);
    uart_init_flag &= ~(1 << ch);
    memset(&uart_shadow[ch], 0, sizeof(uart_shadow[ch]));
    printf("UART %d deinitialized\n", ch);
    return 0;
}

/*
 * uart config [ch] [-b baud] [-d 5|6|7|8] [-p none|odd|even] [-s 1|2] [-dma]
 *   Reconfigure an already-initialized UART channel.
 *   Only supplied options are changed; the rest keep their current values.
 */
static int _uart_config_cmd(int argc, char **argv)
{
    if (argc < 3) {
        goto usage;
    }

    int ch = _check_uart_channel(argv[1]);
    if (ch < 0) {
        return 0;
    }
    if (_check_uart_inited(ch) < 0) {
        return 0;
    }

    WISE_UART_CFG_T cfg = uart_shadow[ch].cfg;
    uint8_t fc_changed = 0;
    uint8_t fc_mode = E_UART_FLOW_NONE;
    uint8_t rts_pin = 0, cts_pin = 0;

    for (int i = 2; i < argc; i++) {
        const char *arg = argv[i];

        if (strcmp(arg, "-b") == 0) {
            if (++i >= argc) {
                printf("-b requires a baud rate value\n");
                return 0;
            }
            uint32_t baud = 0;
            if (!parse_u32_dec_hex(argv[i], &baud) || baud == 0) {
                printf("invalid baud: %s\n", argv[i]);
                return 0;
            }
            cfg.baudrate = baud;
        } else if (strcmp(arg, "-d") == 0) {
            if (++i >= argc) {
                printf("-d requires data bits (5|6|7|8)\n");
                return 0;
            }
            uint32_t d = 0;
            if (!parse_u32_dec_hex(argv[i], &d) || d < 5 || d > 8) {
                printf("invalid data bits: %s (5|6|7|8)\n", argv[i]);
                return 0;
            }
            cfg.data = (uint8_t)(d - 5);
        } else if (strcmp(arg, "-p") == 0) {
            if (++i >= argc) {
                printf("-p requires parity (none|odd|even)\n");
                return 0;
            }
            if (strcmp(argv[i], "none") == 0) {
                cfg.parity = E_UART_PARITY_NONE;
            } else if (strcmp(argv[i], "odd") == 0) {
                cfg.parity = E_UART_PARITY_ODD;
            } else if (strcmp(argv[i], "even") == 0) {
                cfg.parity = E_UART_PARITY_EVEN;
            } else {
                printf("invalid parity: %s (none|odd|even)\n", argv[i]);
                return 0;
            }
        } else if (strcmp(arg, "-s") == 0) {
            if (++i >= argc) {
                printf("-s requires stop bits (1|2)\n");
                return 0;
            }
            if (strcmp(argv[i], "1") == 0) {
                cfg.stop = E_UART_STOP_1_BIT;
            } else if (strcmp(argv[i], "2") == 0) {
                cfg.stop = E_UART_STOP_2_BIT;
            } else {
                printf("invalid stop bits: %s (1|2)\n", argv[i]);
                return 0;
            }
#if (defined CHIP_HAS_DMA) && (defined CHIP_DMA_SUPPORT_PERIPHERAL)
        } else if (strcmp(arg, "-dma") == 0) {
            cfg.dmaEnable = cfg.dmaEnable ? DISABLE : ENABLE;
#endif
        } else if (strcmp(arg, "-fc") == 0) {
            if (i + 1 >= argc) {
                printf("-fc requires <rts_pin> <cts_pin> or 'off'\n");
                return 0;
            }
            if (strcmp(argv[i + 1], "off") == 0) {
                i++;
                fc_mode = E_UART_FLOW_NONE;
                fc_changed = 1;
            } else {
                if (i + 2 >= argc) {
                    printf("-fc requires <rts_pin> <cts_pin>\n");
                    return 0;
                }
                uint32_t rts = 0, cts = 0;
                if (!parse_u32_dec_hex(argv[++i], &rts)) {
                    printf("invalid rts_pin\n");
                    return 0;
                }
                if (!parse_u32_dec_hex(argv[++i], &cts)) {
                    printf("invalid cts_pin\n");
                    return 0;
                }
                rts_pin = (uint8_t)rts;
                cts_pin = (uint8_t)cts;
                fc_mode = E_UART_FLOW_CTS_RTS;
                fc_changed = 1;
            }
        } else {
            printf("unknown option: %s\n", arg);
            return 0;
        }
    }

    wise_uart_config((uint8_t)ch, &cfg);
    wise_uart_enable((uint8_t)ch, WISE_UART_FLAG_BI_DIR);
    uart_shadow[ch].cfg = cfg;

    if (fc_changed) {
        if (fc_mode == E_UART_FLOW_CTS_RTS) {
            static const uint8_t uart_pio_rts_func[] = {
                MODE_PIO_FUNC_UART0_RTS, MODE_PIO_FUNC_UART1_RTS, MODE_PIO_FUNC_UART2_RTS
            };
            static const uint8_t uart_pio_cts_func[] = {
                MODE_PIO_FUNC_UART0_CTS, MODE_PIO_FUNC_UART1_CTS, MODE_PIO_FUNC_UART2_CTS
            };
            wise_gpio_func_cfg(rts_pin, uart_pio_rts_func[ch]);
            wise_gpio_func_cfg(cts_pin, uart_pio_cts_func[ch]);
            uart_shadow[ch].rts_pin = rts_pin;
            uart_shadow[ch].cts_pin = cts_pin;
        }
        wise_uart_set_flow_control((uint8_t)ch, fc_mode);
        uart_shadow[ch].flow_control = fc_mode;
    }

    static const char *data_str[] = {"5bit", "6bit", "7bit", "8bit"};
    static const char *parity_str[] = {"none", "odd", "even"};
    printf("UART %d configured: baud=%lu, data=%s, parity=%s, stop=%sbit",
           ch,
           (unsigned long)cfg.baudrate,
           (cfg.data <= E_UART_DATA_8_BIT) ? data_str[cfg.data] : "?",
           (cfg.parity <= E_UART_PARITY_EVEN) ? parity_str[cfg.parity] : "?",
           (cfg.stop == E_UART_STOP_2_BIT) ? "2" : "1");
#if (defined CHIP_HAS_DMA) && (defined CHIP_DMA_SUPPORT_PERIPHERAL)
    printf(", dma=%s", cfg.dmaEnable ? "on" : "off");
#endif
    printf(", fc=%s", (uart_shadow[ch].flow_control == E_UART_FLOW_CTS_RTS) ? "RTS/CTS" : "off");
    printf("\n");
    return 0;

usage:
    printf("usage: uart config <ch> [-b baud] [-d 5|6|7|8] [-p none|odd|even] [-s 1|2]"
#if (defined CHIP_HAS_DMA) && (defined CHIP_DMA_SUPPORT_PERIPHERAL)
           " [-dma]"
#endif
           " [-fc <rts> <cts> | -fc off]\n");
    printf("  Only supplied options are changed.\n");
    printf("  -fc <rts_pin> <cts_pin> : enable CTS/RTS flow control\n");
    printf("  -fc off                 : disable flow control\n");
    printf("  example: uart config 1 -b 9600\n");
    printf("  example: uart config 1 -fc 4 5\n");
    return 0;
}

/*
 * uart status [ch]
 */
static int _uart_status_cmd(int argc, char **argv)
{
    static const char *data_str[] = {"5bit", "6bit", "7bit", "8bit"};
    static const char *parity_str[] = {"none", "odd", "even"};
    static const char *stop_str[] = {"1bit", "2bit"};

    int start = 0, end = CHIP_UART_CHANNEL_NUM;

    if (argc >= 2) {
        int ch = _check_uart_channel(argv[1]);
        if (ch < 0) {
            return 0;
        }
        start = ch;
        end = ch + 1;
    }

    for (int i = start; i < end; i++) {
#ifdef STDIO_UART_PORT
        if (i == STDIO_UART_PORT) {
            printf("UART %d: console (shell)\n", i);
            continue;
        }
#endif
        if (!(uart_init_flag & (1 << i))) {
            printf("UART %d: not initialized\n", i);
            continue;
        }
        uart_shadow_t *s = &uart_shadow[i];
        WISE_UART_CFG_T *c = &s->cfg;
        printf("UART %d: baud=%lu, data=%s, parity=%s, stop=%s, TX=pin%u, RX=pin%u",
               i,
               (unsigned long)c->baudrate,
               (c->data <= E_UART_DATA_8_BIT) ? data_str[c->data] : "?",
               (c->parity <= E_UART_PARITY_EVEN) ? parity_str[c->parity] : "?",
               (c->stop <= E_UART_STOP_2_BIT) ? stop_str[c->stop] : "?",
               s->tx_pin, s->rx_pin);
#if (defined CHIP_HAS_DMA) && (defined CHIP_DMA_SUPPORT_PERIPHERAL)
        printf(", dma=%s", c->dmaEnable ? "on" : "off");
#endif
        if (s->flow_control == E_UART_FLOW_CTS_RTS) {
            printf(", fc=RTS/CTS(RTS=pin%u, CTS=pin%u)", s->rts_pin, s->cts_pin);
        } else {
            printf(", fc=off");
        }
        printf("\n");
    }
    return 0;
}

/*
 * uart write_char [ch] [byte]
 *   Test: wise_uart_write_char (blocking polling, no DMA)
 *   byte: hex or dec (e.g. 0x41 or 65)
 */
static int _uart_write_char_cmd(int argc, char **argv)
{
    if (argc < 3) {
        goto usage;
    }

    int ch = _check_uart_channel(argv[1]);
    if (ch < 0) {
        return 0;
    }
    if (_check_uart_inited(ch) < 0) {
        return 0;
    }

    uint32_t val = 0;
    if (!parse_u32_dec_hex(argv[2], &val) || val > 0xFF) {
        printf("invalid byte: %s\n", argv[2]);
        return 0;
    }

    int32_t ret = wise_uart_write_char((uint8_t)ch, (uint8_t)val);
    if (ret == WISE_SUCCESS) {
        printf("UART %d write_char 0x%02X OK\n", ch, (uint8_t)val);
    } else {
        printf("UART %d write_char FAIL\n", ch);
    }
    return 0;

usage:
    printf("usage: uart write_char [ch] [byte]\n");
    printf("  byte: 0x00~0xFF\n");
    return 0;
}

/*
 * uart read_char [ch]
 *   Test: wise_uart_read_char (blocking polling with timeout)
 */
static int _uart_read_char_cmd(int argc, char **argv)
{
    if (argc < 2) {
        goto usage;
    }

    int ch = _check_uart_channel(argv[1]);
    if (ch < 0) {
        return 0;
    }
    if (_check_uart_inited(ch) < 0) {
        return 0;
    }

    uint8_t byte = 0;
    printf("UART %d read_char waiting...\n", ch);
    int32_t ret = hal_intf_uart_read_char((uint8_t)ch, &byte);
    if (ret == WISE_SUCCESS) {
        printf("UART %d read_char: 0x%02X ('%c')\n", ch, byte, (byte >= 0x20 && byte < 0x7F) ? byte : '.');
    } else {
        printf("UART %d read_char: timeout (no data)\n", ch);
    }
    return 0;

usage:
    printf("usage: uart read_char [ch]\n");
    return 0;
}

/*
 * uart write [ch] [len]
 *   Test: wise_uart_write (multi-byte, uses DMA if enabled)
 *   Data pattern: 0x01, 0x02, ...
 */
static int _uart_write_cmd(int argc, char **argv)
{
    if (argc < 3) {
        goto usage;
    }

    int ch = _check_uart_channel(argv[1]);
    if (ch < 0) {
        return 0;
    }
    if (_check_uart_inited(ch) < 0) {
        return 0;
    }

    uint32_t len = 0;
    if (!parse_u32_dec_hex(argv[2], &len) || len < 1) {
        printf("invalid len\n");
        return 0;
    }
    if (len > UART_TEST_BUF_LEN) {
        len = UART_TEST_BUF_LEN;
    }

    for (uint32_t i = 0; i < len; i++) {
        uart_test_buf[i] = (uint8_t)(i + 1);
    }

    int32_t ret = wise_uart_write((uint8_t)ch, uart_test_buf, (int)len);
    if (ret == WISE_SUCCESS) {
        printf("UART %d write %lu bytes OK\n", ch, (unsigned long)len);
    } else {
        printf("UART %d write FAIL\n", ch);
    }
    return 0;

usage:
    printf("usage: uart write [ch] [len]\n");
    printf("  Data pattern: 0x01, 0x02, ...\n");
    return 0;
}

/*
 * uart read [ch] [len]
 *   Read up to len bytes and display as hexdump
 */
static int _uart_read_cmd(int argc, char **argv)
{
    if (argc < 3) {
        goto usage;
    }

    int ch = _check_uart_channel(argv[1]);
    if (ch < 0) {
        return 0;
    }
    if (_check_uart_inited(ch) < 0) {
        return 0;
    }

    uint32_t len = 0;
    if (!parse_u32_dec_hex(argv[2], &len) || len < 1) {
        printf("invalid len\n");
        return 0;
    }
    if (len > UART_TEST_BUF_LEN) {
        len = UART_TEST_BUF_LEN;
    }

    printf("UART %d reading up to %lu bytes ...\n", ch, (unsigned long)len);

    int32_t ret = wise_uart_read((uint8_t)ch, uart_test_buf, (int)len);
    if (ret < 0) {
        printf("UART %d read FAIL\n", ch);
        return 0;
    }

    printf("UART %d read %ld bytes:\n", ch, (long)ret);
    if (ret > 0) {
        _uart_hexdump(uart_test_buf, (uint32_t)ret);
    }
    return 0;

usage:
    printf("usage: uart read [ch] [len]\n");
    printf("  Read up to [len] bytes and display as hexdump\n");
    return 0;
}

/*
 * uart write_str [ch] [byte1] [byte2] ...
 *   Send arbitrary bytes (hex or dec)
 */
static int _uart_write_str_cmd(int argc, char **argv)
{
    if (argc < 3) {
        goto usage;
    }

    int ch = _check_uart_channel(argv[1]);
    if (ch < 0) {
        return 0;
    }
    if (_check_uart_inited(ch) < 0) {
        return 0;
    }

    uint32_t len = 0;
    for (int i = 2; i < argc && len < UART_TEST_BUF_LEN; i++) {
        uint32_t val = 0;
        if (!parse_u32_dec_hex(argv[i], &val) || val > 0xFF) {
            printf("invalid byte: %s\n", argv[i]);
            return 0;
        }
        uart_test_buf[len++] = (uint8_t)val;
    }

    int32_t ret = wise_uart_write((uint8_t)ch, uart_test_buf, (int)len);
    if (ret == WISE_SUCCESS) {
        printf("UART %d write_str %lu bytes OK: ", ch, (unsigned long)len);
        for (uint32_t i = 0; i < len; i++) {
            printf("%02X ", uart_test_buf[i]);
        }
        printf("\n");
    } else {
        printf("UART %d write_str FAIL\n", ch);
    }
    return 0;

usage:
    printf("usage: uart write_str [ch] [byte1] [byte2] ...\n");
    printf("  Send arbitrary bytes (hex or dec)\n");
    printf("  example: uart write_str 1 0x48 0x65 0x6C 0x6C 0x6F\n");
    return 0;
}

/*
 * uart dma_burst [ch] [len] [count]
 *   Test: rapid consecutive wise_uart_write with DMA to verify TX guard
 *   Requires UART configured with DMA enabled
 *   Sends [count] DMA transfers of [len] bytes back-to-back
 */
static int _uart_dma_burst_cmd(int argc, char **argv)
{
#if (defined CHIP_HAS_DMA) && (defined CHIP_DMA_SUPPORT_PERIPHERAL)
    if (argc < 4) {
        goto usage;
    }

    int ch = _check_uart_channel(argv[1]);
    if (ch < 0) {
        return 0;
    }

    uint32_t len = 0, count = 0;
    if (!parse_u32_dec_hex(argv[2], &len) || len < 1) {
        printf("invalid len\n");
        return 0;
    }
    if (!parse_u32_dec_hex(argv[3], &count) || count < 1) {
        printf("invalid count\n");
        return 0;
    }
    if (len > UART_TEST_BUF_LEN) {
        len = UART_TEST_BUF_LEN;
    }

    /* Re-init with DMA enabled */
    WISE_UART_CFG_T cfg = uart_shadow[ch].cfg;
    cfg.dmaEnable = ENABLE;
    wise_uart_config((uint8_t)ch, &cfg);
    wise_uart_enable((uint8_t)ch, WISE_UART_FLAG_BI_DIR);

    /* Fill DMA buffer with pattern */
    for (uint32_t i = 0; i < len; i++) {
        uart_dma_test_buf[i] = (uint8_t)(i + 1);
    }

    printf("UART %d DMA burst: %lu bytes x %lu times\n", ch, (unsigned long)len, (unsigned long)count);

    for (uint32_t n = 0; n < count; n++) {
        int32_t ret = wise_uart_write((uint8_t)ch, uart_dma_test_buf, (int)len);
        if (ret != WISE_SUCCESS) {
            printf("  burst #%lu FAIL\n", (unsigned long)(n + 1));
            goto restore;
        }
    }
    printf("UART %d DMA burst: all %lu transfers OK\n", ch, (unsigned long)count);

restore:
    /* Restore to original config */
    wise_uart_config((uint8_t)ch, &uart_shadow[ch].cfg);
    wise_uart_enable((uint8_t)ch, WISE_UART_FLAG_BI_DIR);
    return 0;

usage:
    printf("usage: uart dma_burst [ch] [len] [count]\n");
    printf("  Sends [count] DMA transfers of [len] bytes back-to-back\n");
    printf("  Verifies DMA TX guard (wait_tx_done before new transfer)\n");
    return 0;
#else
    printf("DMA not supported on this platform\n");
    return 0;
#endif
}

/*
 * uart loopback [ch] [byte]
 *   Test: write a byte then immediately read it back
 *   Requires external TX-RX loopback wiring
 */
static int _uart_loopback_cmd(int argc, char **argv)
{
    if (argc < 3) {
        goto usage;
    }

    int ch = _check_uart_channel(argv[1]);
    if (ch < 0) {
        return 0;
    }
    if (_check_uart_inited(ch) < 0) {
        return 0;
    }

    uint32_t val = 0;
    if (!parse_u32_dec_hex(argv[2], &val) || val > 0xFF) {
        printf("invalid byte: %s\n", argv[2]);
        return 0;
    }

    uint8_t tx_byte = (uint8_t)val;
    uint8_t rx_byte = 0;

    printf("UART %d loopback: TX 0x%02X ...\n", ch, tx_byte);

    int32_t ret = wise_uart_write_char((uint8_t)ch, tx_byte);
    if (ret != WISE_SUCCESS) {
        printf("  write_char FAIL\n");
        return 0;
    }

    ret = hal_intf_uart_read_char((uint8_t)ch, &rx_byte);
    if (ret != WISE_SUCCESS) {
        printf("  read_char FAIL (timeout, check TX-RX wiring)\n");
        return 0;
    }

    if (rx_byte == tx_byte) {
        printf("  PASS: RX 0x%02X == TX 0x%02X\n", rx_byte, tx_byte);
    } else {
        printf("  FAIL: RX 0x%02X != TX 0x%02X\n", rx_byte, tx_byte);
    }
    return 0;

usage:
    printf("usage: uart loopback [ch] [byte]\n");
    printf("  Requires external TX-RX loopback wiring\n");
    return 0;
}

#endif /* SHELL_UART */
