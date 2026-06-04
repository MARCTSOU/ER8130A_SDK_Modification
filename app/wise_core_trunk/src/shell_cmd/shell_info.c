#include <stdio.h>

void print_ascii_logo(void)
{
    printf("\n");
    printf("======================================================\n");
    printf("**    ███████╗  ███████╗  ███╗   ███╗  ████████╗    **\n");
    printf("**    ██╔════╝  ██╔════╝  ████╗ ████║  ╚══██╔══╝    **\n");
    printf("**    █████╗    ███████╗  ██╔████╔██║     ██║       **\n");
    printf("**    ██╔══╝         ██║  ██║╚██╔╝██║     ██║       **\n");
    printf("**    ███████╗  ███████║  ██║ ╚═╝ ██║     ██║       **\n");
    printf("**    ╚══════╝  ╚══════╝  ╚═╝     ╚═╝     ╚═╝       **\n");
    printf("**  ╰(￣︶￣)╯  ╰(￣▽￣)╯  ╰(￣ｏ￣)╯  ╰(￣▽￣)╯    **\n");
    printf("======================================================\n");
    printf("\n");
}

void print_shell_info(void)
{
	printf("\n");
	printf("\033[1;36m"// Cyan bold
           "╔═══════════════════════════════════════════╗\n"
           "║         Welcome to ESMT Shell v0.0        ║\n"
           "╚═══════════════════════════════════════════╝\n"
           "\033[0m"); // Reset
	printf("\n");

	printf("\033[1;33m"); // Yellow bold
	printf("Quick Start:\n");
	printf("\033[0m"); // Reset
	printf("  Type '\033[1;32mhelp\033[0m' to see all available commands\n");
	printf("  Use the \033[1mTab\033[0m key for command auto-completion\n");
	printf("\n");

	printf("\033[1;33m"); // Yellow bold
	printf("Keyboard Shortcuts:\n");
	printf("\033[0m"); // Reset
	printf("  \033[1mTab\033[0m             Auto-complete commands and "
           "subcommands\n");
	printf("  \033[1m↑ / ↓\033[0m           Navigate command history\n");
	printf("  \033[1m← / →\033[0m           Move cursor left/right\n");
	printf("  \033[1mCtrl+A / E\033[0m      Jump to start/end of line\n");
	printf("  \033[1mCtrl+U / K\033[0m      Delete to start/end of line\n");
	printf("  \033[1mCtrl+C\033[0m          Cancel current input\n");
	printf("  \033[1mCtrl+L\033[0m          Clear screen\n");
	printf("  \033[1mCtrl+D\033[0m          Exit shell (when line is empty)\n");
	printf("\n");

	printf("\033[1;33m"); // Yellow bold
	printf("Example Commands:\n");
	printf("\033[0m"); // Reset
	printf("  \033[1;32mgpio read 5\033[0m     Read GPIO pin 5\n");
	printf("  \033[1;32mi2c scan\033[0m        Scan I2C bus\n");
	printf("\n");
}
