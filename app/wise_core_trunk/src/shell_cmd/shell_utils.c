/*
 * Copyright (C) 2025 Elite Semiconductor Microelectronics Technology Inc
 * All rights reserved.
 *
 */

#include "shell_utils.h"
#include <stdbool.h>
#include <stdint.h>
#include "wise_sys_api.h"
#include "wise_radio_api.h"
#include "wise_gpio_api.h"

bool parse_u32_dec_hex(const char *s, uint32_t *out)
{
    if (!s || !out) return false;

    uint32_t val = 0;
    int base = 10;

    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) {
        base = 16;
        s += 2;
    }

    if (*s == '\0') {
        return false;
    }

    while (*s) {
        uint8_t c = (uint8_t)*s++;
        uint8_t digit;

        if (c >= '0' && c <= '9') {
            digit = c - '0';
        } else if (base == 16 && c >= 'a' && c <= 'f') {
            digit = c - 'a' + 10;
        } else if (base == 16 && c >= 'A' && c <= 'F') {
            digit = c - 'A' + 10;
        } else {
            return false;
        }

        if (val > (0xFFFFFFFFu - digit) / base)
            return false;

        val = val * base + digit;
    }

    *out = val;
    return true;
}

bool parse_u16_dec_hex(const char *s, uint16_t *out)
{
    uint32_t tmp;
    if (!parse_u32_dec_hex(s, &tmp) || tmp > 0xFFFFu) return false;
    *out = (uint16_t)tmp;
    return true;
}


const char *gpio_pin_func_to_str(uint8_t func)
{
    switch (func) {
    case MODE_PIO_FUNC_GPIO:      return "GPIO";
    case MODE_PIO_FUNC_UART0_TX:  return "UART0_TX";
    case MODE_PIO_FUNC_UART0_RX:  return "UART0_RX";
    case MODE_PIO_FUNC_UART0_RTS: return "UART0_RTS";
    case MODE_PIO_FUNC_UART0_CTS: return "UART0_CTS";
    case MODE_PIO_FUNC_UART1_TX:  return "UART1_TX";
    case MODE_PIO_FUNC_UART1_RX:  return "UART1_RX";
    case MODE_PIO_FUNC_UART1_RTS: return "UART1_RTS";
    case MODE_PIO_FUNC_UART1_CTS: return "UART1_CTS";
    case MODE_PIO_FUNC_UART2_TX:  return "UART2_TX";
    case MODE_PIO_FUNC_UART2_RX:  return "UART2_RX";
    case MODE_PIO_FUNC_UART2_RTS: return "UART2_RTS";
    case MODE_PIO_FUNC_UART2_CTS: return "UART2_CTS";
    case MODE_PIO_FUNC_SPI0_CLK:  return "SPI0_CLK";
    case MODE_PIO_FUNC_SPI0_CS:   return "SPI0_CS";
    case MODE_PIO_FUNC_SPI0_MOSI: return "SPI0_MOSI";
    case MODE_PIO_FUNC_SPI0_MISO: return "SPI0_MISO";
    case MODE_PIO_FUNC_SPI0_HOLD: return "SPI0_HOLD";
    case MODE_PIO_FUNC_SPI0_WP:   return "SPI0_WP";
    case MODE_PIO_FUNC_SPI1_CLK:  return "SPI1_CLK";
    case MODE_PIO_FUNC_SPI1_CS:   return "SPI1_CS";
    case MODE_PIO_FUNC_SPI1_MOSI: return "SPI1_MOSI";
    case MODE_PIO_FUNC_SPI1_MISO: return "SPI1_MISO";
    case MODE_PIO_FUNC_SPI1_HOLD: return "SPI1_HOLD";
    case MODE_PIO_FUNC_SPI1_WP:   return "SPI1_WP";
    case MODE_PIO_FUNC_I2C0_SCL:  return "I2C0_SCL";
    case MODE_PIO_FUNC_I2C0_SDA:  return "I2C0_SDA";
    case MODE_PIO_FUNC_I2C1_SCL:  return "I2C1_SCL";
    case MODE_PIO_FUNC_I2C1_SDA:  return "I2C1_SDA";
    default:                      return "UNKNOWN";
    }
}
