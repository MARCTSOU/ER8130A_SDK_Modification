/* Auto-generated es_platform_components.h */
#ifndef _COMPONENTS_DEFAULT_H
#define _COMPONENTS_DEFAULT_H

#define CONFIG_ER8130 1
#define TARGET_APP 1
#define ES_DEVICE_PMU 1
#define ES_DEVICE_UART 1
#define ES_COMP_ENABLE_UART_0 1
#define ES_DEVICE_RADIO 1
#define ES_DEVICE_RADIO_INTF_NUM 1
#define WORKAROUND_TX 1
#define ES_DEVICE_TIMER 1
#define ES_DEVICE_SPI 1
#define ES_DEVICE_RTC 1
#define ES_DEVICE_I2C 1
#define ES_DEVICE_PWM 1
#define ES_DEVICE_PWMSLOW 1
#define ES_DEVICE_PIO 0

#define DMA_CH0_FUNC 7
#define DMA_CH1_FUNC 8
#define DMA_CH2_FUNC 5
#define DMA_CH3_FUNC 3
#define DMA_CH4_FUNC 4
#define DMA_CH5_FUNC 0

/*
#define DMA_CH2_SPI0_TX 1
#define DMA_CH3_SPI0_RX 1
#define DMA_CH4_AES_AUTH_IN 1
#define DMA_CH5_AES_IN 1
#define DMA_CH6_AES_OUT 1
#define DMA_CH7_UNUSED 1
*/

#define MIDDLEWARE_RETARGET_STDIO 1
#define STDIO_UART_PORT 0
#define CONFIG_HDL_PRINTF 1
#define CONFIG_DRV_PRINTF 1
#define CONFIG_INTF_PRINTF 1
#define CONFIG_API_PRINTF 1
#define MIDDLEWARE_WISE_SHELL_V2 1
#define SHELL_RADIO 1
#define SHELL_TIMER 1
#define SHELL_RTC 1
#define SHELL_SPI 1
#define SHELL_I2C 1
#define SHELL_UART 0
#define SHELL_PWM 1
#define SHELL_PWMSLOW 1
#define SHELL_TRNG 1
#define SHELL_WDT 1
#define SHELL_GPIO 1
#define SHELL_PIO 1
#define SHELL_CRYPTO 1
#define SHELL_NFC 1
#define SHELL_SYS 1
#define MIDDLEWARE_WISE_CTRL_CMD 0
#define MIDDLEWARE_WISE_FLASH_FILESYSTEM 0
#define MIDDLEWARE_WISE_SYSTEM 1

#if MIDDLEWARE_WISE_CTRL_CMD
#define CTRL_CMD_UART_PORT 0
#endif /* MIDDLEWARE_WISE_CTRL_CMD */

/**
 * ============================
 *   External 32.768k Xtal 
 * ============================
 */
#define BOARD_32K_CAP_LPXTAL_I                          63 /* 0-63, LV_LPXTAL_CAP_I_CTRL */
#define BOARD_32K_CAP_LPXTAL_O                          63 /* 0-63, LV_LPXTAL_CAP_O_CTRL */
#define BOARD_32K_MAINCAP_I_EN                          1 /* 0/1, LV_LPXTAL_MAINCAP_I_EN */
#define BOARD_32K_MAINCAP_O_EN                          1 /* 0/1, LV_LPXTAL_MAINCAP_O_EN */
#define BOARD_32K_LPXTAL_GAIN                           0 /* 0-63, LV_LPXTAL_GAIN_CTRL (XO_CONFIG_2). 0 = keep analog default */

#define BOARD_EXT32K_LP_WORKAROUND                      0 /* 0 = disable, 1 = enable */

#endif /* _COMPONENTS_DEFAULT_H */
