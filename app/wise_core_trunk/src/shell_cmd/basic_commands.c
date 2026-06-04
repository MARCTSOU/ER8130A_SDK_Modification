#include "wise_shell_v2/src/shell.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "types.h"
#include "shell_utils.h"

#include "api/wise_sys_api.h"
/* ========================================================================== */
/* help Command                                                               */
/* ========================================================================== */

static int cmd_help(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    size_t cmd_count                   = 0;
    const shell_command_t *const *cmds = shell_get_commands(&cmd_count);

    printf("\r\n");
    printf("Available commands:\r\n");

    for (size_t i = 0; i < cmd_count; i++) {
        const shell_command_t *cmd = cmds[i];
        if (!cmd || !cmd->name) {
            continue;
        }

        printf("  %-12s", cmd->name);

        if (cmd->subcmds && cmd->subcmd_count > 0) {
            printf(" <subcmd>");
        }

        if (cmd->help) {
            printf("  - %s", cmd->help);
        }
        printf("\r\n");
    }

    printf("\r\nType '<command>' for subcommands\r\n\r\n");
    return 0;
}

SHELL_CMD_AUTO(help, cmd_help, "Show available commands");

/* ========================================================================== */
/* usage Command                                                              */
/* ========================================================================== */

static int cmd_usage(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    extern void print_shell_info(void);
    print_shell_info();
    return 0;
}

SHELL_CMD_AUTO(usage, cmd_usage, "Show keyboard shortcuts");

/* ========================================================================== */
/* mem Command - Memory Read/Write                                            */
/* ========================================================================== */

static int cmd_mem(int argc, char **argv)
{
    if (argc < 2) {
        printf("Usage:\r\n");
        printf("  mem <addr>\r\n");
        printf("  mem <addr> <value>\r\n");
        printf("  mem <addr> -c <count>\r\n");
        return -1;
    }

    uint32_t addr;
    if (parse_hex_or_dec(argv[1], &addr)) {
        printf("Error: Invalid address\r\n");
        return -1;
    }

    if (argc == 2) {
        printf("0x%08lX: 0x%08lX\r\n", (unsigned long)addr, (unsigned long)REG_R32(addr));
        return 0;
    }

    if ((argc == 4) && (strcmp(argv[2], "-c") == 0)) {
        uint32_t count;
        if (parse_hex_or_dec(argv[3], &count)) {
            printf("Error: Invalid count\r\n");
            return -1;
        }

        printf("Memory dump at 0x%08lX (%lu words):\r\n", (unsigned long)addr, (unsigned long)count);
        for (uint32_t i = 0; i < count; i++) {
            if ((i % 4) == 0) {
                printf("0x%08lX:", (unsigned long)(addr + i * 4));
            }
            printf(" %08lX", (unsigned long)REG_R32(addr + i * 4));
            if ((i % 4) == 3 || i == count - 1) {
                printf("\r\n");
            }
        }
        return 0;
    }

    if (argc == 3) {
        uint32_t value;
        if (parse_hex_or_dec(argv[2], &value)) {
            printf("Error: Invalid value\r\n");
            return -1;
        }

        REG_W32(addr, value);
        printf("0x%08lX <- 0x%08lX\r\n", (unsigned long)addr, (unsigned long)value);
        return 0;
    }

    printf("Error: Invalid parameters\r\n");
    return -1;
}

SHELL_CMD_AUTO(mem, cmd_mem, "Memory read/write");

static int cmd_dump(int argc, char **argv)
{
    uint32_t addr;
    uint32_t len;
    if (argc == 3) {
        addr = strtoul(argv[1], NULL, 16);
        len  = strtoul(argv[2], NULL, 16);
        printf("addr=%lx len=%lx\n", addr, len);
        dump_buffer((unsigned char *)addr, len);
        return 0;
    } else {
        printf("input error!\n");
        printf("Usage:dump addr(HEX) length(HEX)\n");
    }
    return 0;
}

SHELL_CMD_AUTO(dump, cmd_dump, "dump memory");

static int cmd_read8(int argc, char **argv)
{
    uint32_t reg;
    uint8_t value;

    if (argc == 2) {
        reg   = strtoul(argv[1], NULL, 16);
        value = *(volatile unsigned char *)(reg);
        printf("r %08lx=> %02x\n", reg, value);
        return 0;
    } else {
        printf("Invalid parameters\nUsage:\n");
        printf("r8 addr_hex\n");
    }
    return 0;
}

SHELL_CMD_AUTO(r8, cmd_read8, "read a byte");

static int cmd_write8(int argc, char **argv)
{
    uint32_t reg   = 0;
    uint32_t value = 0;
    uint8_t wVal   = 0;

    if (argc == 3) {
        reg                              = strtoul(argv[1], NULL, 16);
        value                            = strtoul(argv[2], NULL, 16);
        wVal                             = value & 0xff;
        *(volatile unsigned char *)(reg) = wVal;
        printf("w %08lx %02x=> %02x\n", reg, wVal, *(volatile unsigned char *)(reg));
        return 0;
    } else {
        printf("input error!\n");
        printf("w8 addr_hex value_hex\n");
    }
    return 0;
}

SHELL_CMD_AUTO(w8, cmd_write8, "write a byte");

static int cmd_read32(int argc, char **argv)
{
    uint32_t reg;
    uint32_t value;

    if (argc == 2) {
        reg   = strtoul(argv[1], NULL, 16);
        value = *(volatile uint32_t *)(reg);
        printf("r %08lx=> %08lx\n", reg, value);
        return 0;
    } else {
        printf("input error!\n");
        printf("r32 addr_hex\n");
    }
    return 0;
}

SHELL_CMD_AUTO(r32, cmd_read32, "read a word");

static int cmd_write32(int argc, char **argv)
{
    uint32_t reg;
    uint32_t value;

    if (argc == 3) {
        reg                         = strtoul(argv[1], NULL, 16);
        value                       = strtoul(argv[2], NULL, 16);
        *(volatile uint32_t *)(reg) = value;
        printf("w %08lx %08lx=> %08lx\n", reg, value, *(volatile uint32_t *)(reg));
        return 0;
    } else {
        printf("input error!\n");
        printf("w32 addr_hex value_hex\n");
    }
    return 0;
}

SHELL_CMD_AUTO(w32, cmd_write32, "write a word");

/* ========================================================================== */
/* reset Command - sw reset                                                   */
/* ========================================================================== */

static int cmd_reset(int argc, char **argv)
{
    // NVIC_SystemReset();
    wise_sys_chip_reset();

    return 0;
}

SHELL_CMD_AUTO(reset, cmd_reset, "system reboot");
