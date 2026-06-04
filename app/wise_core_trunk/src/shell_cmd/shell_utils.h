#ifndef SHELL_UTILS_H
#define SHELL_UTILS_H

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>

#ifndef CLI_PRINTF
#define CLI_PRINTF printf
#endif

static inline int parse_hex_or_dec(const char *str, uint32_t *out)
{
    if (!str || !out) {
        return -1;
    }

    char *endptr;
    unsigned long val;

    if (str[0] == '0' && (str[1] == 'x' || str[1] == 'X')) {
        val = strtoul(str, &endptr, 16);
    } else {
        val = strtoul(str, &endptr, 0);
    }

    if (*endptr != '\0') {
        return -1;
    }

    *out = (uint32_t)val;
    return 0;
}
bool parse_u16_dec_hex(const char *s, uint16_t *out);
bool parse_u32_dec_hex(const char *s, uint32_t *out);
extern const char *gpio_pin_func_to_str(uint8_t func);
#endif /* SHELL_UTILS_H */
