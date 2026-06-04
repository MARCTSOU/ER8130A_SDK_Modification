#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "wmbus_datalink_dbg_msg_buf.h"

uint8_t g_wmbus_dbg_msg_level = WMBUS_DBG_MSG_ERROR;

uint8_t wmbus_link_get_dbg_msg_level(void){
    return g_wmbus_dbg_msg_level;
}

void wmbus_link_set_dbg_msg_level(uint8_t level){
    g_wmbus_dbg_msg_level = level;
}

void wmbus_link_init_dbg_msg_buf(WMBUS_dbg_msg_buf_t *strBuf) {
    strBuf->count = 0;
    memset(strBuf->buffer, 0, sizeof(strBuf->buffer));
}

uint8_t wmbus_link_add_dbg_msg(WMBUS_dbg_msg_buf_t *strBuf, const char *str) {
    if (strBuf->count >= WMBUS_DEBUG_MAX_NUM) {
        printf("Error: Buffer is full!\n");
        return -1;
    }

    uint16_t len = strlen(str);
    if (len >= WMBUS_DEBUG_MAX_STRING_LEN) {
        len = WMBUS_DEBUG_MAX_STRING_LEN - 1;
    }

    memcpy(strBuf->buffer[strBuf->count], str, len);
    strBuf->buffer[strBuf->count][len] = '\0';  //the end of string
    strBuf->count++;

    return 0;
}

void wmbus_link_dump_dbg_msg(const WMBUS_dbg_msg_buf_t *strBuf) {
    if(strBuf->count == 0){
        //printf("There is no debug message\n");
    }

    for (uint8_t i = 0; i < strBuf->count; i++) {
        printf("i=%d, %s", i, strBuf->buffer[i]);
    }
}

void wmbus_link_clear_dbg_msg(WMBUS_dbg_msg_buf_t *strBuf) {
    memset(strBuf->buffer, 0, sizeof(strBuf->buffer));
    strBuf->count = 0;
}

void dbg_dump_byte(uint8_t* tmp_buf, uint8_t* tag, uint8_t* p_dump, int length){
    int buf_idx = 0;                // write index
    int remain  = WMBUS_DEBUG_MAX_STRING_LEN; // remain length
    int i = 0;

	//clear buffer
	memset(tmp_buf, 0, WMBUS_DEBUG_MAX_STRING_LEN);
	
    buf_idx += snprintf((char*)&tmp_buf[buf_idx], remain, "%s(%d): ", tag, length);
    remain   = WMBUS_DEBUG_MAX_STRING_LEN - buf_idx;

    for (i = 0; i < length && remain > 0; i++) {
        if (i % 16 == 0) {
            buf_idx += snprintf((char*)&tmp_buf[buf_idx], remain, "[0x%02X ", p_dump[i]);
        } else if (i % 16 == 8) {
            buf_idx += snprintf((char*)&tmp_buf[buf_idx], remain, "| 0x%02X ", p_dump[i]);
        } else if (i % 16 == 15 || i == length - 1) {
            buf_idx += snprintf((char*)&tmp_buf[buf_idx], remain, "0x%02X]\n", p_dump[i]);
        } else {
            buf_idx += snprintf((char*)&tmp_buf[buf_idx], remain, "0x%02X ", p_dump[i]);
        }
        remain = WMBUS_DEBUG_MAX_STRING_LEN - buf_idx;
    }

    if (remain > 0) {
        snprintf((char*)&tmp_buf[buf_idx], remain, "\n");
    }
}

