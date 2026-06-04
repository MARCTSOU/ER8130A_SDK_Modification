/*
 * Copyright (C) 2025 Elite Semiconductor Microelectronics Technology Inc
 * All rights reserved.
 *
 */

#include "wise_radio_wmbus_api.h"
#include "mbedtls/aes.h"
//#include "wise_radio_api.h"
#include "internal_radio_ctrl.h"
#include "util_crc.h"
#include "util.h"
#include "wise_wmbus_crypto/wise_wmbus_crypto.h"

void platform_crypto_init(void)
{
	wise_wmbus_crypto_init();
}

void platform_crypto_set_key(uint8_t* newKey)
{
	wise_wmbus_crypto_set_key(newKey);
}

void platform_crypto_get_key(uint8_t* key)
{
	wise_wmbus_crypto_get_key(key);
}

uint8_t platform_crypto_encrypt(uint8_t *input, uint8_t *output, uint8_t *iv, uint16_t length, uint8_t encryptedBlocks)
{
    wise_wmbus_crypto_encrypt(input, output, iv, length, encryptedBlocks);
}

void platform_crypto_decrypt(uint8_t *input, uint8_t *output, uint8_t *iv, uint16_t length)
{
    wise_wmbus_crypto_decrypt(input, output, iv, length);
}
