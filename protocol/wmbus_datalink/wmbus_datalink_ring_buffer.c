#include "wmbus_datalink_ring_buffer.h"
#include <string.h>

#include "wmbus_datalink_dbg_msg_buf.h"


uint8_t wmbus_read_last_index = 0xff;

wmbus_ring_buffer_t rb;
wmbus_ring_buffer_t* rb_p = &rb;

extern uint16_t wmbus_max_tx_queue;
extern uint16_t wmbus_max_buffer_len;

void wmbus_link_ring_buffer_init(uint16_t ring_buffer_max, uint16_t buffer_max_len) {
	rb_p = &rb;

    rb_p->head = 0;
    rb_p->tail = 0;
    rb_p->count = 0;
    memset(rb_p->lengths, 0, sizeof(rb_p->lengths));

	// alloc tx_queue.buffer
	rb_p->buffer = (uint8_t **)calloc(ring_buffer_max, sizeof(uint8_t *));
	if (!rb_p->buffer) {
		printf("calloc failed: tx_queue.buffer\n");
		return;
	}
	
	for (uint16_t j = 0; j < ring_buffer_max; j++) {
		rb_p->buffer[j] = (uint8_t *)calloc(buffer_max_len, sizeof(uint8_t));
		if (!rb_p->buffer[j]) {
			printf("calloc failed: tx_queue.buffer[%d]\n", j);
			return;
		}
	}
	
	// lengths
	rb_p->lengths = (uint16_t *)calloc(ring_buffer_max, sizeof(uint16_t));
	if (!rb_p->lengths) {
		printf("calloc failed: tx_queue.lengths\n");
		return;
	}
}

bool wmbus_link_ring_buffer_is_empty(void) {
    if(rb_p->count == 0){
        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "ring buffer is empty, rb_p=0x%x\n", rb_p);
    }

    return (rb_p->count == 0);
}

bool wmbus_link_ring_buffer_is_full(void) {
    if(rb_p->count == wmbus_max_tx_queue){
        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "buffer_is_full\n");
    }

    return (rb_p->count == wmbus_max_tx_queue);
}

bool wmbus_link_ring_buffer_write(const uint8_t *data, uint16_t length) {
    if (wmbus_link_ring_buffer_is_full() || (length > wmbus_max_buffer_len) || (length == 0)) {
        return false;
    }

    memcpy(rb_p->buffer[rb_p->head], data, length);
    rb_p->lengths[rb_p->head] = length;
    rb_p->head = (rb_p->head + 1) % wmbus_max_tx_queue;
    rb_p->count++;
    
    //printf("%s, rb_p=0x%x, head=%d, tail=%d, count=%d\n", __func__, rb_p, rb_p->head, rb_p->tail, rb_p->count); //javi
    return true;
}

bool wmbus_link_ring_buffer_read_clear(uint8_t *data, uint16_t *length) {
    if (wmbus_link_ring_buffer_is_empty()) {
        return false;
    }

    *length = rb_p->lengths[rb_p->tail];
    memcpy(data, rb_p->buffer[rb_p->tail], *length);

    // clean this data
    rb_p->lengths[rb_p->tail] = 0;

    rb_p->tail = (rb_p->tail + 1) % wmbus_max_tx_queue;
    rb_p->count--;
    
    return true;
}

bool wmbus_link_ring_buffer_read(uint8_t *data, uint16_t *length) {
    //printf("%s, rb_p=0x%x\n", __func__, rb_p);    //javi
    if (wmbus_link_ring_buffer_is_empty()) {
        return false;
    }

    *length = rb_p->lengths[rb_p->tail];
    if(*length > wmbus_max_buffer_len){
        //printf(" *length =%d is more than wmbus_max_buffer_len=%d\n", *length, wmbus_max_buffer_len); //javi
        return false;
    }
    memcpy(data, rb_p->buffer[rb_p->tail], *length);
    
    //printf("%s, rb_p=0x%x, head=%d, tail=%d, count=%d, *length =%d\n", __func__, rb_p, rb_p->head, rb_p->tail, rb_p->count, *length); //javi

    //record the index that be read
    wmbus_read_last_index = rb_p->tail;

    return true;
}

bool wmbus_link_ring_buffer_read_next(uint8_t *data, uint16_t *length) {
    //printf("%s, rb_p=0x%x\n", __func__, rb_p);    //javi
    if (wmbus_link_ring_buffer_is_empty()) {
        return false;
    }

    if(rb_p->count <=1){
        //printf("%s, rb_p->count=%d without next one\n", __func__, rb_p->count);    //javi
        return false;
    }

    uint8_t next_one = (rb_p->tail + 1) % wmbus_max_tx_queue;
     
    *length = rb_p->lengths[next_one];
    if(*length > wmbus_max_buffer_len){
        //printf(" *length =%d is more than wmbus_max_buffer_len=%d\n", *length, wmbus_max_buffer_len); //javi
        return false;
    }
    memcpy(data, rb_p->buffer[next_one], *length);
    
    //printf("%s, rb_p=0x%x, head=%d, tail=%d, count=%d, *length =%d\n", __func__, rb_p, rb_p->head, rb_p->tail, rb_p->count, *length); //javi

    return true;
}

bool wmbus_link_ring_buffer_remove(void) {
    if (wmbus_link_ring_buffer_is_empty()) {
        return false;
    }

    //printf("%s, rb_p=0x%x, head=%d, tail=%d, count=%d\n", __func__, rb_p, rb_p->head, rb_p->tail, rb_p->count); //javi

    rb_p->tail = (rb_p->tail + 1) % wmbus_max_tx_queue;
    rb_p->count--;

    return true;
}

void wmbus_link_ring_buffer_free(void){
    //printf("%s, rb_p=0x%x\n", __func__, rb_p);  //javi

    if (!rb_p || rb_p->count == 0) return;

    // free tx_queue.buffer[j]
    if (rb_p->buffer) {
        for (uint16_t j = 0; j < wmbus_max_tx_queue; j++) {
            if (rb_p->buffer[j]) {
                free(rb_p->buffer[j]);
                rb_p->buffer[j] = NULL;
            }
        }
        free(rb_p->buffer);
        rb_p->buffer = NULL;
    }

    // free tx_queue.lengths
    if (rb_p->lengths) {
        free(rb_p->lengths);
        rb_p->lengths = NULL;
    }

    // free connections
    rb_p->head = 0;
    rb_p->tail = 0;
    rb_p->count = 0;
}

void wmbus_link_dump_ring_buffer_data(void) {
	printf("%s, rb_p=0x%x\n", __func__, rb_p);
    for (uint8_t i = 0; i < rb_p->count; ++i) {
        uint8_t index = (rb_p->tail + i) % wmbus_max_tx_queue;
        if(rb_p->lengths[index] > wmbus_max_buffer_len){
            printf("rb_p->lengths[%d] : %u invalid\n ", index, rb_p->lengths[index]);
            return;
        }
        printf("[index %u] Len: %u, Data: ", index, rb_p->lengths[index]);
        for (uint16_t j = 0; j < rb_p->lengths[index]; ++j) {
            printf("0x%02x ", rb_p->buffer[index][j]);
        }
        printf("\n");
    }
}

