# Generated Makefile for wise_core_trunk project
# Based on Eclipse CDT configuration with multi-configuration support

#######################################
# Build Configuration Management
#######################################
TARGET = wise_core_trunk

# Available configurations: subg_soc_9005, subg_soc_9005_mbus, m2c_es22, subg_soc_9006, subg_soc_9006_half_retention, subg_soc_9006_full_retention
CONFIG_TYPE ?= subg_soc_9005

# Configuration-specific settings
ifeq ($(CONFIG_TYPE),subg_soc_9005)
PLATFORM = subg_soc_9005
CONFIG_DESCRIPTION = ER8130_TC01 phy0 only
CONFIG_IS_MBUS = false
CONFIG_HW_VARIANT = TC01
endif
ifeq ($(CONFIG_TYPE),subg_soc_9005_mbus)
PLATFORM = subg_soc_9005
CONFIG_DESCRIPTION = for test mbus on soc 9005
CONFIG_IS_MBUS = true
CONFIG_HW_VARIANT = STANDARD
endif
ifeq ($(CONFIG_TYPE),m2c_es22)
PLATFORM = subg_soc_9005
CONFIG_DESCRIPTION = M2Comm ES22 PIN config
CONFIG_IS_MBUS = true
CONFIG_HW_VARIANT = ES22
endif
ifeq ($(CONFIG_TYPE),subg_soc_9006)
PLATFORM = subg_soc_9006
CONFIG_DESCRIPTION = 
CONFIG_IS_MBUS = false
CONFIG_HW_VARIANT = STANDARD
endif
ifeq ($(CONFIG_TYPE),subg_soc_9006_half_retention)
PLATFORM = subg_soc_9006
CONFIG_DESCRIPTION = 
CONFIG_IS_MBUS = false
CONFIG_HW_VARIANT = STANDARD
endif

# Configuration validation
VALID_CONFIGS := subg_soc_9005 subg_soc_9005_mbus m2c_es22 subg_soc_9006 subg_soc_9006_half_retention subg_soc_9006_full_retention

ifeq ($(filter $(CONFIG_TYPE),$(VALID_CONFIGS)),)
    $(error Invalid CONFIG_TYPE: $(CONFIG_TYPE). Valid options: $(VALID_CONFIGS))
endif

# Dynamic build directory based on configuration
BUILD_DIR = build_$(CONFIG_TYPE)

# Platform/radio_lib base path:
#   subg_soc_9006 stays in wise_core_v2; other platforms moved to platform_dev / radio_lib_dev
ifeq ($(PLATFORM),subg_soc_9006)
PLATFORM_BASE   = ../../wise_core_v2/platform
RADIO_LIB_BASE  = ../../wise_core_v2/radio_lib
else
PLATFORM_BASE   = ../../platform_dev
RADIO_LIB_BASE  = ../../radio_lib_dev
endif

#######################################
# Toolchain configuration
#######################################
PREFIX = arm-none-eabi-
CC = $(PREFIX)gcc
AS = $(PREFIX)gcc -x assembler-with-cpp
CP = $(PREFIX)objcopy
SZ = $(PREFIX)size
AR = $(PREFIX)ar
LD = $(PREFIX)gcc

#######################################
# Build configuration
#######################################
# Build mode: 0 = Release, 1 = Debug
DEBUG ?= 0
RELEASE ?= 0
SIZE ?= 0
ECLIPSE ?= 1

# Configuration: normal or mbus
CONFIG ?= normal

# Optimization level (CONFIG_TYPE-specific, Eclipse-based)
ifeq ($(ECLIPSE), 1)
DEBUG = 0
ifeq ($(CONFIG_TYPE),subg_soc_9005)
OPT = -Os
else ifeq ($(CONFIG_TYPE),subg_soc_9005_mbus)
OPT = -O3
else ifeq ($(CONFIG_TYPE),m2c_es22)
OPT = -Os
else ifeq ($(CONFIG_TYPE),subg_soc_9006)
OPT = -Os
else ifeq ($(CONFIG_TYPE),subg_soc_9006_half_retention)
OPT = -Os
endif
endif

# Fallback optimization level for non-ECLIPSE builds
ifeq ($(ECLIPSE), 0)
ifeq ($(SIZE), 1)
DEBUG = 0
OPT = -Os
else ifeq ($(RELEASE), 1)
DEBUG = 0
OPT = -O2
else ifeq ($(DEBUG), 1)
OPT = -O0
else
OPT = -O2
endif
endif

#######################################
# CPU and Architecture
#######################################
CPU = -mcpu=cortex-m3
MCU = $(CPU) -march=armv7-m -mthumb -mlittle-endian -munaligned-access

#######################################
# C sources
#######################################
C_SOURCES = \
../../middleware/retarget/retarget.c \
../../middleware/wise_ctrl_cmd/wise_ctrl_cmd.c \
../../middleware/wise_ctrl_cmd/wise_ctrl_packet.c \
../../middleware/wise_flash_filesystem/wise_file_system.c \
../../middleware/wise_kermit/kermit.c \
../../middleware/wise_kermit/wise_kermit.c \
../../middleware/wise_nvm/wise_nvm.c \
../../middleware/wise_nvm/wise_nvm_api.c \
../../middleware/wise_radio_precfg/wise_radio_precfg.c \
../../middleware/wise_shell_v2/src/cmdhist.c \
../../middleware/wise_shell_v2/src/shell.c \
../../middleware/wise_shell_v2/src/shell_complete.c \
../../middleware/wise_shell_v2/src/shell_input.c \
../../middleware/wise_shell_v2/src/shell_render.c \
../../middleware/wise_shell_v2/src/shell_cmd.c \
../../middleware/wise_shell_v2/intf/intf_shell.c \
src/shell_cmd/basic_commands.c \
src/shell_cmd/shell_info.c \
src/shell_cmd/shell_utils.c \
src/shell_cmd/cmd_crypto.c \
src/shell_cmd/cmd_fs.c \
src/shell_cmd/cmd_gpio.c \
src/shell_cmd/cmd_i2c.c \
src/shell_cmd/cmd_kermit.c \
src/shell_cmd/cmd_nfc.c \
src/shell_cmd/cmd_pio.c \
src/shell_cmd/cmd_pwm.c \
src/shell_cmd/cmd_pwmslow.c \
src/shell_cmd/cmd_rf.c \
src/shell_cmd/cmd_rtc.c \
src/shell_cmd/cmd_spi.c \
src/shell_cmd/cmd_uart.c \
src/shell_cmd/cmd_sys.c \
src/shell_cmd/cmd_timer.c \
src/shell_cmd/cmd_trng.c \
src/shell_cmd/cmd_wdt.c \
src/shell_cmd/cmd_wmbus.c \
src/shell_cmd/functions/fmt_print.c \
src/shell_cmd/functions/func_fs.c \
src/shell_cmd/functions/func_rf.c \
../../middleware/wise_system/wise_common.c \
../../middleware/wise_system/wise_event.c \
../../middleware/wise_system/wise_schlr.c \
../../wise_core_v2/api/wise_core.c \
../../wise_core_v2/api/wise_crypto_api.c \
../../wise_core_v2/api/wise_efuse_api.c \
../../wise_core_v2/api/wise_flash_api.c \
../../wise_core_v2/api/wise_gpio_api.c \
../../wise_core_v2/api/wise_gptmr_api.c \
../../wise_core_v2/api/wise_i2c_api.c \
../../wise_core_v2/api/wise_nfc_api.c \
../../wise_core_v2/api/wise_pmu_api.c \
../../wise_core_v2/api/wise_pwm_api.c \
../../wise_core_v2/api/wise_pwmslow_api.c \
../../wise_core_v2/api/wise_rtc_api.c \
../../wise_core_v2/api/wise_spi_api.c \
../../wise_core_v2/api/wise_sys_api.c \
../../wise_core_v2/api/wise_tick_api.c \
../../wise_core_v2/api/wise_trng_api.c \
../../wise_core_v2/api/wise_uart_api.c \
../../wise_core_v2/api/wise_wdt_api.c \
../../wise_core_v2/api/wise_wutmr_api.c \
../../wise_core_v2/api/wise_xcvr_api.c \
../../wise_core_v2/core_utils/util.c \
../../wise_core_v2/core_utils/util_debug_log.c \
../../wise_core_v2/core_utils/wise_fifo.c \
../../wise_core_v2/platform/hal_intf/hal_intf_crypto.c \
../../wise_core_v2/platform/hal_intf/hal_intf_dma.c \
../../wise_core_v2/platform/hal_intf/hal_intf_efuse.c \
../../wise_core_v2/platform/hal_intf/hal_intf_extpmu.c \
../../wise_core_v2/platform/hal_intf/hal_intf_flash.c \
../../wise_core_v2/platform/hal_intf/hal_intf_gpio.c \
../../wise_core_v2/platform/hal_intf/hal_intf_gptmr.c \
../../wise_core_v2/platform/hal_intf/hal_intf_i2c.c \
../../wise_core_v2/platform/hal_intf/hal_intf_nfc.c \
../../wise_core_v2/platform/hal_intf/hal_intf_pio.c \
../../wise_core_v2/platform/hal_intf/hal_intf_pmu.c \
../../wise_core_v2/platform/hal_intf/hal_intf_pwm.c \
../../wise_core_v2/platform/hal_intf/hal_intf_pwmslow.c \
../../wise_core_v2/platform/hal_intf/hal_intf_rtc.c \
../../wise_core_v2/platform/hal_intf/hal_intf_spi.c \
../../wise_core_v2/platform/hal_intf/hal_intf_sys.c \
../../wise_core_v2/platform/hal_intf/hal_intf_trng.c \
../../wise_core_v2/platform/hal_intf/hal_intf_uart.c \
../../wise_core_v2/platform/hal_intf/hal_intf_wdt.c \
../../wise_core_v2/platform/hal_intf/hal_intf_wutmr.c \
../../wise_core_v2/radio_lib/hal_intf_radio.c \
../../wise_core_v2/radio_lib/util_bitstream_codec.c \
../../wise_core_v2/radio_lib/util_crc.c \
../../wise_core_v2/radio_lib/wise_radio_802154_api.c \
../../wise_core_v2/radio_lib/wise_radio_api.c \
../../wise_core_v2/radio_lib/wise_radio_ble_api.c \
../../wise_core_v2/radio_lib/wise_radio_wmbus_api.c \
../../wise_core_v2/radio_lib/wmbus_parameters.c \
src/main.c

# Platform-specific sources
ifeq ($(PLATFORM),subg_soc_9003)
# No additional sources for subg_soc_9003
endif

ifeq ($(PLATFORM),subg_soc_9005)
C_SOURCES += \
../../platform_dev/subg_soc_9005/drv/hal_drv_aes.c \
../../platform_dev/subg_soc_9005/drv/hal_drv_dma.c \
../../platform_dev/subg_soc_9005/drv/hal_drv_efuse.c \
../../platform_dev/subg_soc_9005/drv/hal_drv_extpmu.c \
../../platform_dev/subg_soc_9005/drv/hal_drv_flash.c \
../../platform_dev/subg_soc_9005/drv/hal_drv_gpio.c \
../../platform_dev/subg_soc_9005/drv/hal_drv_gptmr.c \
../../platform_dev/subg_soc_9005/drv/hal_drv_i2c.c \
../../platform_dev/subg_soc_9005/drv/hal_drv_nfc.c \
../../platform_dev/subg_soc_9005/drv/hal_drv_pio.c \
../../platform_dev/subg_soc_9005/drv/hal_drv_pmu.c \
../../platform_dev/subg_soc_9005/drv/hal_drv_pwm.c \
../../platform_dev/subg_soc_9005/drv/hal_drv_pwmslow.c \
../../platform_dev/subg_soc_9005/drv/hal_drv_rtc.c \
../../platform_dev/subg_soc_9005/drv/hal_drv_sha.c \
../../platform_dev/subg_soc_9005/drv/hal_drv_spi.c \
../../platform_dev/subg_soc_9005/drv/hal_drv_sys.c \
../../platform_dev/subg_soc_9005/drv/hal_drv_trng.c \
../../platform_dev/subg_soc_9005/drv/hal_drv_uart.c \
../../platform_dev/subg_soc_9005/drv/hal_drv_wdt.c \
../../platform_dev/subg_soc_9005/drv/hal_drv_wutmr.c \
../../platform_dev/subg_soc_9005/hdl/aes_er8130.c \
../../platform_dev/subg_soc_9005/hdl/dma_er8130.c \
../../platform_dev/subg_soc_9005/hdl/efuse_er8130.c \
../../platform_dev/subg_soc_9005/hdl/extpmu_er8130.c \
../../platform_dev/subg_soc_9005/hdl/flctl_er8130.c \
../../platform_dev/subg_soc_9005/hdl/gpio_er8130.c \
../../platform_dev/subg_soc_9005/hdl/gptmr_er8130.c \
../../platform_dev/subg_soc_9005/hdl/i2c_er8130.c \
../../platform_dev/subg_soc_9005/hdl/nfc_er8130.c \
../../platform_dev/subg_soc_9005/hdl/pio_er8130.c \
../../platform_dev/subg_soc_9005/hdl/pmu_er8130.c \
../../platform_dev/subg_soc_9005/hdl/pwm_er8130.c \
../../platform_dev/subg_soc_9005/hdl/pwmslow_er8130.c \
../../platform_dev/subg_soc_9005/hdl/rtc_er8130.c \
../../platform_dev/subg_soc_9005/hdl/sha_er8130.c \
../../platform_dev/subg_soc_9005/hdl/spi_er8130.c \
../../platform_dev/subg_soc_9005/hdl/sys_er8130.c \
../../platform_dev/subg_soc_9005/hdl/trng_er8130.c \
../../platform_dev/subg_soc_9005/hdl/uart_er8130.c \
../../platform_dev/subg_soc_9005/hdl/wdt_er8130.c \
../../platform_dev/subg_soc_9005/hdl/wutmr_er8130.c \
../../radio_lib_dev/subg_soc_9005/ana_er8130.c \
../../radio_lib_dev/subg_soc_9005/bbp_er8130.c \
../../radio_lib_dev/subg_soc_9005/hal_drv_radio.c \
../../radio_lib_dev/subg_soc_9005/mac_er8130.c \
../../radio_lib_dev/subg_soc_9005/modem_config.c \
../../platform_dev/subg_soc_9005/arm_core/cmsis/esmt/Source/system_er81xx.c \
../../platform_dev/subg_soc_9005/arm_core/cmsis/esmt/Source/startup_er81xx.c
endif

ifeq ($(PLATFORM),subg_soc_9006)
C_SOURCES += \
../../wise_core_v2/platform/subg_soc_9006/drv/hal_drv_aes.c \
../../wise_core_v2/platform/subg_soc_9006/drv/hal_drv_dma.c \
../../wise_core_v2/platform/subg_soc_9006/drv/hal_drv_efuse.c \
../../wise_core_v2/platform/subg_soc_9006/drv/hal_drv_extpmu.c \
../../wise_core_v2/platform/subg_soc_9006/drv/hal_drv_flash.c \
../../wise_core_v2/platform/subg_soc_9006/drv/hal_drv_gpio.c \
../../wise_core_v2/platform/subg_soc_9006/drv/hal_drv_gptmr.c \
../../wise_core_v2/platform/subg_soc_9006/drv/hal_drv_i2c.c \
../../wise_core_v2/platform/subg_soc_9006/drv/hal_drv_nfc.c \
../../wise_core_v2/platform/subg_soc_9006/drv/hal_drv_pio.c \
../../wise_core_v2/platform/subg_soc_9006/drv/hal_drv_pmu.c \
../../wise_core_v2/platform/subg_soc_9006/drv/hal_drv_pwm.c \
../../wise_core_v2/platform/subg_soc_9006/drv/hal_drv_pwmslow.c \
../../wise_core_v2/platform/subg_soc_9006/drv/hal_drv_rtc.c \
../../wise_core_v2/platform/subg_soc_9006/drv/hal_drv_sha.c \
../../wise_core_v2/platform/subg_soc_9006/drv/hal_drv_spi.c \
../../wise_core_v2/platform/subg_soc_9006/drv/hal_drv_sys.c \
../../wise_core_v2/platform/subg_soc_9006/drv/hal_drv_trng.c \
../../wise_core_v2/platform/subg_soc_9006/drv/hal_drv_uart.c \
../../wise_core_v2/platform/subg_soc_9006/drv/hal_drv_wdt.c \
../../wise_core_v2/platform/subg_soc_9006/drv/hal_drv_wutmr.c \
../../wise_core_v2/platform/subg_soc_9006/hdl/aes_er8130.c \
../../wise_core_v2/platform/subg_soc_9006/hdl/dma_er8130.c \
../../wise_core_v2/platform/subg_soc_9006/hdl/efuse_er8130.c \
../../wise_core_v2/platform/subg_soc_9006/hdl/extpmu_er8130.c \
../../wise_core_v2/platform/subg_soc_9006/hdl/flctl_er8130.c \
../../wise_core_v2/platform/subg_soc_9006/hdl/gpio_er8130.c \
../../wise_core_v2/platform/subg_soc_9006/hdl/gptmr_er8130.c \
../../wise_core_v2/platform/subg_soc_9006/hdl/i2c_er8130.c \
../../wise_core_v2/platform/subg_soc_9006/hdl/nfc_er8130.c \
../../wise_core_v2/platform/subg_soc_9006/hdl/pio_er8130.c \
../../wise_core_v2/platform/subg_soc_9006/hdl/pmu_er8130.c \
../../wise_core_v2/platform/subg_soc_9006/hdl/pwm_er8130.c \
../../wise_core_v2/platform/subg_soc_9006/hdl/pwmslow_er8130.c \
../../wise_core_v2/platform/subg_soc_9006/hdl/rtc_er8130.c \
../../wise_core_v2/platform/subg_soc_9006/hdl/sha_er8130.c \
../../wise_core_v2/platform/subg_soc_9006/hdl/spi_er8130.c \
../../wise_core_v2/platform/subg_soc_9006/hdl/sys_er8130.c \
../../wise_core_v2/platform/subg_soc_9006/hdl/trng_er8130.c \
../../wise_core_v2/platform/subg_soc_9006/hdl/uart_er8130.c \
../../wise_core_v2/platform/subg_soc_9006/hdl/wdt_er8130.c \
../../wise_core_v2/platform/subg_soc_9006/hdl/wutmr_er8130.c \
../../wise_core_v2/radio_lib/subg_soc_9006/ana_er8130.c \
../../wise_core_v2/radio_lib/subg_soc_9006/bbp_er8130.c \
../../wise_core_v2/radio_lib/subg_soc_9006/hal_drv_radio.c \
../../wise_core_v2/radio_lib/subg_soc_9006/mac_er8130.c \
../../wise_core_v2/radio_lib/subg_soc_9006/modem_config.c \
../../wise_core_v2/platform/subg_soc_9006/arm_core/cmsis/esmt/Source/system_er81xx.c \
../../wise_core_v2/platform/subg_soc_9006/arm_core/cmsis/esmt/Source/startup_er81xx.c
endif

# Add mbus configuration sources (CONFIG_TYPE-specific)
ifeq ($(CONFIG_TYPE),subg_soc_9005_mbus)
C_SOURCES += \
../../middleware/wise_shell/commands/cmd_wmbus.c \
../../middleware/wise_wmbus_crypto/wise_wmbus_crypto.c \
../../third_party/mbedtls/library/aes.c \
../../third_party/mbedtls/library/aesce.c \
../../third_party/mbedtls/library/aesni.c \
../../third_party/mbedtls/library/aria.c \
../../third_party/mbedtls/library/asn1parse.c \
../../third_party/mbedtls/library/asn1write.c \
../../third_party/mbedtls/library/base64.c \
../../third_party/mbedtls/library/bignum.c \
../../third_party/mbedtls/library/bignum_core.c \
../../third_party/mbedtls/library/bignum_mod.c \
../../third_party/mbedtls/library/bignum_mod_raw.c \
../../third_party/mbedtls/library/camellia.c \
../../third_party/mbedtls/library/ccm.c \
../../third_party/mbedtls/library/chacha20.c \
../../third_party/mbedtls/library/chachapoly.c \
../../third_party/mbedtls/library/cipher.c \
../../third_party/mbedtls/library/cipher_wrap.c \
../../third_party/mbedtls/library/cmac.c \
../../third_party/mbedtls/library/constant_time.c \
../../third_party/mbedtls/library/ctr_drbg.c \
../../third_party/mbedtls/library/debug.c \
../../third_party/mbedtls/library/des.c \
../../third_party/mbedtls/library/dhm.c \
../../third_party/mbedtls/library/ecdh.c \
../../third_party/mbedtls/library/ecdsa.c \
../../third_party/mbedtls/library/ecjpake.c \
../../third_party/mbedtls/library/ecp.c \
../../third_party/mbedtls/library/ecp_curves.c \
../../third_party/mbedtls/library/ecp_curves_new.c \
../../third_party/mbedtls/library/entropy.c \
../../third_party/mbedtls/library/entropy_poll.c \
../../third_party/mbedtls/library/error.c \
../../third_party/mbedtls/library/gcm.c \
../../third_party/mbedtls/library/hkdf.c \
../../third_party/mbedtls/library/hmac_drbg.c \
../../third_party/mbedtls/library/lmots.c \
../../third_party/mbedtls/library/lms.c \
../../third_party/mbedtls/library/md.c \
../../third_party/mbedtls/library/md5.c \
../../third_party/mbedtls/library/memory_buffer_alloc.c \
../../third_party/mbedtls/library/mps_reader.c \
../../third_party/mbedtls/library/mps_trace.c \
../../third_party/mbedtls/library/net_sockets.c \
../../third_party/mbedtls/library/nist_kw.c \
../../third_party/mbedtls/library/oid.c \
../../third_party/mbedtls/library/padlock.c \
../../third_party/mbedtls/library/pem.c \
../../third_party/mbedtls/library/pk.c \
../../third_party/mbedtls/library/pk_wrap.c \
../../third_party/mbedtls/library/pkcs12.c \
../../third_party/mbedtls/library/pkcs5.c \
../../third_party/mbedtls/library/pkcs7.c \
../../third_party/mbedtls/library/pkparse.c \
../../third_party/mbedtls/library/pkwrite.c \
../../third_party/mbedtls/library/platform.c \
../../third_party/mbedtls/library/platform_util.c \
../../third_party/mbedtls/library/poly1305.c \
../../third_party/mbedtls/library/psa_crypto.c \
../../third_party/mbedtls/library/psa_crypto_aead.c \
../../third_party/mbedtls/library/psa_crypto_cipher.c \
../../third_party/mbedtls/library/psa_crypto_client.c \
../../third_party/mbedtls/library/psa_crypto_driver_wrappers_no_static.c \
../../third_party/mbedtls/library/psa_crypto_ecp.c \
../../third_party/mbedtls/library/psa_crypto_ffdh.c \
../../third_party/mbedtls/library/psa_crypto_hash.c \
../../third_party/mbedtls/library/psa_crypto_mac.c \
../../third_party/mbedtls/library/psa_crypto_pake.c \
../../third_party/mbedtls/library/psa_crypto_rsa.c \
../../third_party/mbedtls/library/psa_crypto_se.c \
../../third_party/mbedtls/library/psa_crypto_slot_management.c \
../../third_party/mbedtls/library/psa_crypto_storage.c \
../../third_party/mbedtls/library/psa_its_file.c \
../../third_party/mbedtls/library/psa_util.c \
../../third_party/mbedtls/library/ripemd160.c \
../../third_party/mbedtls/library/rsa.c \
../../third_party/mbedtls/library/rsa_alt_helpers.c \
../../third_party/mbedtls/library/sha1.c \
../../third_party/mbedtls/library/sha256.c \
../../third_party/mbedtls/library/sha3.c \
../../third_party/mbedtls/library/sha512.c \
../../third_party/mbedtls/library/ssl_cache.c \
../../third_party/mbedtls/library/ssl_ciphersuites.c \
../../third_party/mbedtls/library/ssl_client.c \
../../third_party/mbedtls/library/ssl_cookie.c \
../../third_party/mbedtls/library/ssl_debug_helpers_generated.c \
../../third_party/mbedtls/library/ssl_msg.c \
../../third_party/mbedtls/library/ssl_ticket.c \
../../third_party/mbedtls/library/ssl_tls.c \
../../third_party/mbedtls/library/ssl_tls12_client.c \
../../third_party/mbedtls/library/ssl_tls12_server.c \
../../third_party/mbedtls/library/ssl_tls13_client.c \
../../third_party/mbedtls/library/ssl_tls13_generic.c \
../../third_party/mbedtls/library/ssl_tls13_keys.c \
../../third_party/mbedtls/library/ssl_tls13_server.c \
../../third_party/mbedtls/library/threading.c \
../../third_party/mbedtls/library/timing.c \
../../third_party/mbedtls/library/version.c \
../../third_party/mbedtls/library/version_features.c \
../../third_party/mbedtls/library/x509.c \
../../third_party/mbedtls/library/x509_create.c \
../../third_party/mbedtls/library/x509_crl.c \
../../third_party/mbedtls/library/x509_crt.c \
../../third_party/mbedtls/library/x509_csr.c \
../../third_party/mbedtls/library/x509write.c \
../../third_party/mbedtls/library/x509write_crt.c \
../../third_party/mbedtls/library/x509write_csr.c
else ifeq ($(CONFIG_TYPE),m2c_es22)
C_SOURCES += \
../../middleware/wise_shell/commands/cmd_wmbus.c \
../../middleware/wise_wmbus_crypto/wise_wmbus_crypto.c \
../../third_party/mbedtls/library/aes.c \
../../third_party/mbedtls/library/aesce.c \
../../third_party/mbedtls/library/aesni.c \
../../third_party/mbedtls/library/aria.c \
../../third_party/mbedtls/library/asn1parse.c \
../../third_party/mbedtls/library/asn1write.c \
../../third_party/mbedtls/library/base64.c \
../../third_party/mbedtls/library/bignum.c \
../../third_party/mbedtls/library/bignum_core.c \
../../third_party/mbedtls/library/bignum_mod.c \
../../third_party/mbedtls/library/bignum_mod_raw.c \
../../third_party/mbedtls/library/camellia.c \
../../third_party/mbedtls/library/ccm.c \
../../third_party/mbedtls/library/chacha20.c \
../../third_party/mbedtls/library/chachapoly.c \
../../third_party/mbedtls/library/cipher.c \
../../third_party/mbedtls/library/cipher_wrap.c \
../../third_party/mbedtls/library/cmac.c \
../../third_party/mbedtls/library/constant_time.c \
../../third_party/mbedtls/library/ctr_drbg.c \
../../third_party/mbedtls/library/debug.c \
../../third_party/mbedtls/library/des.c \
../../third_party/mbedtls/library/dhm.c \
../../third_party/mbedtls/library/ecdh.c \
../../third_party/mbedtls/library/ecdsa.c \
../../third_party/mbedtls/library/ecjpake.c \
../../third_party/mbedtls/library/ecp.c \
../../third_party/mbedtls/library/ecp_curves.c \
../../third_party/mbedtls/library/ecp_curves_new.c \
../../third_party/mbedtls/library/entropy.c \
../../third_party/mbedtls/library/entropy_poll.c \
../../third_party/mbedtls/library/error.c \
../../third_party/mbedtls/library/gcm.c \
../../third_party/mbedtls/library/hkdf.c \
../../third_party/mbedtls/library/hmac_drbg.c \
../../third_party/mbedtls/library/lmots.c \
../../third_party/mbedtls/library/lms.c \
../../third_party/mbedtls/library/md.c \
../../third_party/mbedtls/library/md5.c \
../../third_party/mbedtls/library/memory_buffer_alloc.c \
../../third_party/mbedtls/library/mps_reader.c \
../../third_party/mbedtls/library/mps_trace.c \
../../third_party/mbedtls/library/net_sockets.c \
../../third_party/mbedtls/library/nist_kw.c \
../../third_party/mbedtls/library/oid.c \
../../third_party/mbedtls/library/padlock.c \
../../third_party/mbedtls/library/pem.c \
../../third_party/mbedtls/library/pk.c \
../../third_party/mbedtls/library/pk_wrap.c \
../../third_party/mbedtls/library/pkcs12.c \
../../third_party/mbedtls/library/pkcs5.c \
../../third_party/mbedtls/library/pkcs7.c \
../../third_party/mbedtls/library/pkparse.c \
../../third_party/mbedtls/library/pkwrite.c \
../../third_party/mbedtls/library/platform.c \
../../third_party/mbedtls/library/platform_util.c \
../../third_party/mbedtls/library/poly1305.c \
../../third_party/mbedtls/library/psa_crypto.c \
../../third_party/mbedtls/library/psa_crypto_aead.c \
../../third_party/mbedtls/library/psa_crypto_cipher.c \
../../third_party/mbedtls/library/psa_crypto_client.c \
../../third_party/mbedtls/library/psa_crypto_driver_wrappers_no_static.c \
../../third_party/mbedtls/library/psa_crypto_ecp.c \
../../third_party/mbedtls/library/psa_crypto_ffdh.c \
../../third_party/mbedtls/library/psa_crypto_hash.c \
../../third_party/mbedtls/library/psa_crypto_mac.c \
../../third_party/mbedtls/library/psa_crypto_pake.c \
../../third_party/mbedtls/library/psa_crypto_rsa.c \
../../third_party/mbedtls/library/psa_crypto_se.c \
../../third_party/mbedtls/library/psa_crypto_slot_management.c \
../../third_party/mbedtls/library/psa_crypto_storage.c \
../../third_party/mbedtls/library/psa_its_file.c \
../../third_party/mbedtls/library/psa_util.c \
../../third_party/mbedtls/library/ripemd160.c \
../../third_party/mbedtls/library/rsa.c \
../../third_party/mbedtls/library/rsa_alt_helpers.c \
../../third_party/mbedtls/library/sha1.c \
../../third_party/mbedtls/library/sha256.c \
../../third_party/mbedtls/library/sha3.c \
../../third_party/mbedtls/library/sha512.c \
../../third_party/mbedtls/library/ssl_cache.c \
../../third_party/mbedtls/library/ssl_ciphersuites.c \
../../third_party/mbedtls/library/ssl_client.c \
../../third_party/mbedtls/library/ssl_cookie.c \
../../third_party/mbedtls/library/ssl_debug_helpers_generated.c \
../../third_party/mbedtls/library/ssl_msg.c \
../../third_party/mbedtls/library/ssl_ticket.c \
../../third_party/mbedtls/library/ssl_tls.c \
../../third_party/mbedtls/library/ssl_tls12_client.c \
../../third_party/mbedtls/library/ssl_tls12_server.c \
../../third_party/mbedtls/library/ssl_tls13_client.c \
../../third_party/mbedtls/library/ssl_tls13_generic.c \
../../third_party/mbedtls/library/ssl_tls13_keys.c \
../../third_party/mbedtls/library/ssl_tls13_server.c \
../../third_party/mbedtls/library/threading.c \
../../third_party/mbedtls/library/timing.c \
../../third_party/mbedtls/library/version.c \
../../third_party/mbedtls/library/version_features.c \
../../third_party/mbedtls/library/x509.c \
../../third_party/mbedtls/library/x509_create.c \
../../third_party/mbedtls/library/x509_crl.c \
../../third_party/mbedtls/library/x509_crt.c \
../../third_party/mbedtls/library/x509_csr.c \
../../third_party/mbedtls/library/x509write.c \
../../third_party/mbedtls/library/x509write_crt.c \
../../third_party/mbedtls/library/x509write_csr.c
endif

#######################################
# C defines (Configuration-specific)
#######################################
ifeq ($(CONFIG_TYPE),subg_soc_9005)
C_DEFS = \
-DPLATFORM_NAME=\"subg_soc_9005\" \
-D"GIT_VER=${GIT_SHA}" \
-D__STACK_SIZE=0x1000 \
-D__HEAP_SIZE=0x4000 \
-DTARGET_APP \
-DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" \
-DDEBUG_LOG_ENABLED \
-DHW_VARIANT_TC01
endif

ifeq ($(CONFIG_TYPE),subg_soc_9005_mbus)
C_DEFS = \
-DPLATFORM_NAME=\"subg_soc_9005\" \
-D"GIT_VER=${GIT_SHA}" \
-D__STACK_SIZE=0x1000 \
-D__HEAP_SIZE=0x4000 \
-DTARGET_APP \
-DCONFIG_ER8130 \
-DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" \
-DWISE_WMBUS_SW_HELPER \
-DPLATFORM_COMPONENTS_FILE=\"cfg_9005_mbus/components_9005_mbus.h\"
endif

ifeq ($(CONFIG_TYPE),m2c_es22)
C_DEFS = \
-DPLATFORM_NAME=\"subg_soc_9005\" \
-D"GIT_VER=${GIT_SHA}" \
-D__STACK_SIZE=0x1000 \
-D__HEAP_SIZE=0x4000 \
-DTARGET_APP \
-DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" \
-DBOARD_CONFIG_FILE=\"board_m2c_es22.h\" \
-DWISE_WMBUS_SW_HELPER \
-DHW_VARIANT_ES22
endif

ifeq ($(CONFIG_TYPE),subg_soc_9006)
C_DEFS = \
-DPLATFORM_NAME=\"subg_soc_9006\" \
-D"GIT_VER=${GIT_SHA}" \
-D__STACK_SIZE=0x1000 \
-D__HEAP_SIZE=0x4000 \
-DTARGET_APP \
-DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" \
-DDEBUG_LOG_ENABLED \
-DWMBUS_SCENARIO_SPEC_TESTING \
-DES_PFM_VERIFY
endif

ifeq ($(CONFIG_TYPE),subg_soc_9006_half_retention)
C_DEFS = \
-DPLATFORM_NAME=\"subg_soc_9006\" \
-D"GIT_VER=${GIT_SHA}" \
-D__STACK_SIZE=0x1000 \
-D__HEAP_SIZE=0x3000 \
-DTARGET_APP \
-DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" \
-DDEBUG_LOG_ENABLED \
-DWMBUS_SCENARIO_SPEC_TESTING \
-DDMA_POOL
endif

# Debug mode handling
ifeq ($(DEBUG), 1)
C_DEFS += -DDEBUG_LOG_ENABLED
endif

#######################################
# C includes
#######################################
C_INCLUDES = \
-I. \
-Iconfig \
-Isrc \
-I../../boards \
-I../../wise_core_v2 \
-I../../wise_core_v2/api \
-I../../wise_core_v2/core_utils \
-I../../wise_core_v2/platform/hal_intf \
-I$(PLATFORM_BASE)/$(PLATFORM) \
-I$(PLATFORM_BASE)/$(PLATFORM)/arm_core \
-I$(PLATFORM_BASE)/$(PLATFORM)/arm_core/cmsis \
-I$(PLATFORM_BASE)/$(PLATFORM)/arm_core/cmsis/esmt/Include \
-I$(PLATFORM_BASE)/$(PLATFORM)/arm_core/cmsis/Core/Include \
-I$(PLATFORM_BASE)/$(PLATFORM)/drv \
-I$(PLATFORM_BASE)/$(PLATFORM)/hdl \
-I../../wise_core_v2/radio_lib \
-I$(RADIO_LIB_BASE)/$(PLATFORM) \
-I../../middleware \
-I../../middleware/wise_system \
-I../../middleware/wise_shell_v2 \
-Isrc/shell_cmd \
-I../../middleware/wise_ctrl_cmd \
-I../../middleware/wise_flash_filesystem \
-I../../middleware/wise_kermit \
-I../../middleware/wise_radio_precfg \
-I../../middleware/wise_nvm \

# Third party includes
C_INCLUDES += \
-Ithird_party/mbedtls/include

# Additional includes for ECLIPSE mode
ifeq ($(ECLIPSE), 1)
C_INCLUDES += \
-I../../third_party/mbedtls/configs \
-I../../boards \
-I$(PLATFORM_BASE)/$(PLATFORM)/arm_core/cmsis/include \
-I$(RADIO_LIB_BASE)/$(PLATFORM)
endif

# Additional includes for mbus configuration (CONFIG_TYPE-specific)
ifeq ($(CONFIG_TYPE),subg_soc_9005_mbus)
C_INCLUDES += \
-I../../middleware/wise_wmbus_crypto \
-I../../third_party/mbedtls/include \
-I../../third_party/mbedtls/configs
else ifeq ($(CONFIG_TYPE),m2c_es22)
C_INCLUDES += \
-I../../middleware/wise_wmbus_crypto \
-I../../third_party/mbedtls/include \
-I../../third_party/mbedtls/configs
endif

#######################################
# Compile flags (based on Eclipse configuration)
#######################################
# Eclipse configuration detected:
# - Optimization: -Os
# - Debug level: -g3
# - C standard: gnu11
# - Warning flags: -Werror -Wall
# - Compilation options: -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections
# - Eclipse has -Wall: Yes
# - Eclipse has -Werror: Yes
# - Eclipse has -ffunction-sections: Yes
# - Eclipse has -fdata-sections: Yes
# - Eclipse has -Wno-array-bounds: Yes
# - Warning decision: Using Eclipse warning configuration
# - Compilation decision: Using Eclipse compilation options

# Eclipse warning detection details:
# Found warning option: name='Generate errors instead of warnings (-Werror)', value='true', superClass='ilg.gnuarmeclipse.managedbuild.cross.option.warnings.toerrors'
# Found warning option: name='Enable all common warnings (-Wall)', value='true', superClass='ilg.gnuarmeclipse.managedbuild.cross.option.warnings.allwarn'
# Found warning option: name='Other warning flags', value='-Wno-error=unused-function -Wno-array-bounds', superClass='ilg.gnuarmeclipse.managedbuild.cross.option.warnings.other'

# Eclipse compilation options detection details:
# Found compilation option: name='Message length (-fmessage-length=0)', value='true', superClass='ilg.gnuarmeclipse.managedbuild.cross.option.optimization.messagelength'
# Message-length option: 'Message length (-fmessage-length=0)'='true' → interpreted as '-fmessage-length=0'
# Found compilation option: name=''char' is signed (-fsigned-char)', value='true', superClass='ilg.gnuarmeclipse.managedbuild.cross.option.optimization.signedchar'
# Found compilation option: name='Function sections (-ffunction-sections)', value='true', superClass='ilg.gnuarmeclipse.managedbuild.cross.option.optimization.functionsections'
# Found compilation option: name='Data sections (-fdata-sections)', value='true', superClass='ilg.gnuarmeclipse.managedbuild.cross.option.optimization.datasections'
# Found compilation option: name='Disable builtin (-fno-builtin)', value='false', superClass='ilg.gnuarmeclipse.managedbuild.cross.option.optimization.nobuiltin'
# Found compilation option: name='Link-time optimizer (-flto)', value='false', superClass='ilg.gnuarmeclipse.managedbuild.cross.option.optimization.lto'
# Found compilation option: name='Enable all common warnings (-Wall)', value='true', superClass='ilg.gnuarmeclipse.managedbuild.cross.option.warnings.allwarn'
# Found compilation option: name='Remove unused sections (-Xlinker --gc-sections)', value='true', superClass='ilg.gnuarmeclipse.managedbuild.cross.option.c.linker.gcsections'
# Found compilation option: name='Print removed sections (-Xlinker --print-gc-sections)', value='false', superClass='ilg.gnuarmeclipse.managedbuild.cross.option.c.linker.printgcsections'
# Found compilation option: name='Remove unused sections (-Xlinker --gc-sections)', value='true', superClass='ilg.gnuarmeclipse.managedbuild.cross.option.cpp.linker.gcsections'

# Base compiler flags (CONFIG_TYPE-specific, Eclipse-integrated)
# - Non-mbus warning decision: Using Eclipse warning configuration
# - Mbus warning decision: Using Eclipse mbus warning configuration
# - Compilation decision: Using Eclipse compilation options
# - Array bounds decision: Using Eclipse -Wno-array-bounds setting

ifeq ($(CONFIG_TYPE),subg_soc_9005)
CFLAGS = $(MCU) $(C_DEFS) $(C_INCLUDES) $(OPT) -Werror -Wall -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -std=gnu11 -Wno-array-bounds
else ifeq ($(CONFIG_TYPE),subg_soc_9005_mbus)
CFLAGS = $(MCU) $(C_DEFS) $(C_INCLUDES) $(OPT) -Wall -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -std=gnu11
else ifeq ($(CONFIG_TYPE),m2c_es22)
CFLAGS = $(MCU) $(C_DEFS) $(C_INCLUDES) $(OPT) -Wall -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -std=gnu11 -Wno-array-bounds
else ifeq ($(CONFIG_TYPE),subg_soc_9006)
CFLAGS = $(MCU) $(C_DEFS) $(C_INCLUDES) $(OPT) -Werror -Wall -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -std=gnu11 -Wno-array-bounds
else ifeq ($(CONFIG_TYPE),subg_soc_9006_half_retention)
CFLAGS = $(MCU) $(C_DEFS) $(C_INCLUDES) $(OPT) -Werror -Wall -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -std=gnu11 -Wno-array-bounds
endif

CFLAGS += -fdiagnostics-color=always

# Additional warning controls for ECLIPSE mode (CONFIG_TYPE-specific)
ifeq ($(ECLIPSE), 1)
ifeq ($(CONFIG_TYPE),subg_soc_9005)
CFLAGS += -Werror -Wno-error=array-bounds -Wno-error=unused-function
else ifeq ($(CONFIG_TYPE),subg_soc_9005_mbus)
CFLAGS += -Wno-error=unused-function
else ifeq ($(CONFIG_TYPE),m2c_es22)
CFLAGS += -Wno-error=array-bounds -Wno-error=unused-function
else ifeq ($(CONFIG_TYPE),subg_soc_9006)
CFLAGS += -Werror -Wno-error=array-bounds -Wno-error=unused-function
else ifeq ($(CONFIG_TYPE),subg_soc_9006_half_retention)
CFLAGS += -Werror -Wno-error=array-bounds -Wno-error=unused-function
endif
endif

# C standard and compilation flags are included in CONFIG_TYPE-specific CFLAGS above

# Debug information (Eclipse-configured)
ifeq ($(ECLIPSE), 1)
CFLAGS += -g3
else ifeq ($(DEBUG), 1)
CFLAGS += -g3
else ifeq ($(RELEASE), 1)
CFLAGS += -g1
else ifeq ($(SIZE), 1)
CFLAGS += -g1
else
CFLAGS += -g -gdwarf-2
endif

# Generate dependency information
CFLAGS += -MMD -MP -MF"$(@:%.o=%.d)"

#######################################
# Link flags
#######################################
# Linker script
ifeq ($(CONFIG_TYPE),subg_soc_9005)
LDSCRIPT = ldscripts/default_9005.ld
else ifeq ($(CONFIG_TYPE),subg_soc_9006)
LDSCRIPT = ldscripts/default_9006.ld
else ifeq ($(CONFIG_TYPE),subg_soc_9006_half_retention)
LDSCRIPT = ldscripts/default_9006_half_retention.ld
endif

# Base linker configuration
LIBS = #-lc -lm -lnosys
LIBDIR =

# Additional linker flags for ECLIPSE mode
ifeq ($(ECLIPSE), 1)
LDFLAGS = $(MCU) --specs=nano.specs --specs=nosys.specs -T$(LDSCRIPT) -Xlinker --gc-sections -Wl,-Map=$(BUILD_DIR)/$(TARGET).map
endif

#######################################
# Build the application
#######################################
# List of objects
OBJECTS = $(addprefix $(BUILD_DIR)/,$(notdir $(C_SOURCES:.c=.o)))
vpath %.c $(sort $(dir $(C_SOURCES)))

# List of dependency files
DEPS = $(OBJECTS:.o=.d)

# Default action: incremental build (only recompile changed files)
all: do-build
rebuild: build-after-clean

# Sequential build: clean first, then build
build-after-clean: clean
	@echo "Starting build process..."
	@mkdir -p $(BUILD_DIR)
	@rm -f $(BUILD_DIR)/.build_messages.tmp
	@$(MAKE) --no-print-directory do-build

# Actual build target
do-build: $(BUILD_DIR)/$(TARGET).elf $(BUILD_DIR)/$(TARGET).hex $(BUILD_DIR)/$(TARGET).bin
	@$(MAKE) --no-print-directory build-summary

# Build objects
$(BUILD_DIR)/%.o: %.c Makefile | $(BUILD_DIR)
	@echo "CC $<"
	@mkdir -p $(BUILD_DIR)
	@$(CC) -c $(CFLAGS) $< -o $@ 2>&1 | tee -a $(BUILD_DIR)/.build_messages.tmp

# Build the ELF
$(BUILD_DIR)/$(TARGET).elf: $(OBJECTS) Makefile
	@echo "LD $@"
	@$(LD) $(OBJECTS) $(LDFLAGS) -o $@ 2>&1 | tee -a $(BUILD_DIR)/.build_messages.tmp
	@$(SZ) $@

# Build HEX
$(BUILD_DIR)/%.hex: $(BUILD_DIR)/%.elf | $(BUILD_DIR)
	@echo "OBJCOPY $@"
	@$(CP) -O ihex $< $@
	
# Build BIN
$(BUILD_DIR)/%.bin: $(BUILD_DIR)/%.elf | $(BUILD_DIR)
	@echo "OBJCOPY $@"
	@$(CP) -O binary -S $< $@
	
# Create build directory
$(BUILD_DIR):
	@mkdir -p $@

#######################################
# Clean up
#######################################
clean:
	@echo "Cleaning..."
	@rm -fR $(BUILD_DIR)
  
#######################################
# Flash programming (requires pyocd)
#######################################
burn: $(BUILD_DIR)/$(TARGET).bin
	@echo "Programming flash..."
	@pyocd flash --target=cortex-m3 $<

#######################################
# Show help
#######################################
help:
	@echo "Available targets:",	@echo "  all       - Build the project (incremental)"
	@echo "  rebuild   - Clean then build (full rebuild)"
	@echo "  clean     - Remove build files"
	@echo "  burn      - Flash the binary (requires pyocd)"
	@echo "  help      - Show this help"
	@echo \
	@echo "Build options:"
	@echo "  DEBUG=1   - Debug build (-O0 optimization)"
	@echo "  RELEASE=1 - Release build (-O2 optimization for performance)"
	@echo "  SIZE=1    - Size optimized build (-Os + additional macros + gnu11)"
	@echo "  ECLIPSE=1 - Eclipse compatible build (default, -Os + all Eclipse settings + -g3)"
	@echo "  -j<N>     - Parallel build with N jobs (e.g., make -j8)"
	@echo \
	@echo "Platform selection (default: subg_soc_9005):"
	@echo "  make PLATFORM=subg_soc_9003"
	@echo "  make PLATFORM=subg_soc_9005"
	@echo "  make PLATFORM=ble_soc_a001"
	@echo \
	@echo "Configuration options (default: normal):"
	@echo "  CONFIG=normal - Standard configuration"
	@echo "  CONFIG=mbus   - WMBus configuration with crypto support (mbedTLS + wise_wmbus_crypto)"
	@echo \
	@echo "Output directories (automatically created):"
	@echo "  CONFIG=normal -> build_$$(PLATFORM)/ (e.g., build_subg_soc_9005/)"
	@echo "  CONFIG=mbus   -> build_$$(PLATFORM)_mbus/ (e.g., build_subg_soc_9005_mbus/)"
	@echo \
	@echo "Examples:"
	@echo "  make -j8                    - Fast parallel Eclipse-compatible build (default) -> build_subg_soc_9005/"
	@echo "  make -j8 RELEASE=1         - Fast parallel release build (performance)"
	@echo "  make -j8 SIZE=1            - Fast parallel size-optimized build (enhanced)"
	@echo "  make -j8 ECLIPSE=1         - Fast parallel Eclipse-compatible build"
	@echo "  make -j8 PLATFORM=subg_soc_9003 - Parallel build for 9003 platform"
	@echo "  make -j8 CONFIG=mbus       - Parallel build with mbus configuration -> build_subg_soc_9005_mbus/"
	@echo "  make -j8 CONFIG=mbus RELEASE=1 - Parallel mbus release build -> build_subg_soc_9005_mbus/"

#######################################
# Build Summary
#######################################
build-summary:
	@echo "========================================="
	@echo "Build Summary:"
	@echo "========================================="
	@if test -f $(BUILD_DIR)/.build_messages.tmp; then \
		ERROR_COUNT=$$(grep "error:" $(BUILD_DIR)/.build_messages.tmp 2>/dev/null | wc -l); \
		WARNING_COUNT=$$(grep "warning:" $(BUILD_DIR)/.build_messages.tmp 2>/dev/null | wc -l); \
		printf "Compilation completed with: Errors: %s, Warnings: %s\n" "$$ERROR_COUNT" "$$WARNING_COUNT"; \
		if [ "$$ERROR_COUNT" -gt 0 ] 2>/dev/null; then \
			echo "  Status: Build failed"; \
		elif [ "$$WARNING_COUNT" -gt 0 ] 2>/dev/null; then \
			echo "  Status: Build successful (with warnings)"; \
		else \
			echo "  Status: Build successful"; \
		fi; \
		rm -f $(BUILD_DIR)/.build_messages.tmp; \
	else \
		echo "Compilation completed with: Errors: 0, Warnings: 0"; \
		echo "  Status: Build successful"; \
	fi
	@echo "========================================="

# Test build summary independently
test-summary:
	@echo "Testing build-summary target..."
	@echo "Current BUILD_DIR: $(BUILD_DIR)"
	@echo "Creating test log file..."
	@mkdir -p $(BUILD_DIR)
	@echo "test.c:10: warning: unused variable 'test'" > $(BUILD_DIR)/.build_messages.tmp
	@echo "test.c:20: error: syntax error" >> $(BUILD_DIR)/.build_messages.tmp
	@echo "main.c:15: warning: implicit declaration" >> $(BUILD_DIR)/.build_messages.tmp
	@$(MAKE) --no-print-directory build-summary

#######################################
# Dependencies
#######################################
-include $(DEPS)

.PHONY: all clean burn help build-after-clean do-build build-summary test-summary
