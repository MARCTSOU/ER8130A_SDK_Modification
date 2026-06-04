/*
 * Copyright (C) 2025 Elite Semiconductor Microelectronics Technology Inc
 * All rights reserved.
 *
 */

#include "wmbus_datalink_dtm.h"
#include "platform_intf_rf.h"
#include "es_platform_components.h"


void wmbus_link_DTM_init(uint8_t role, uint8_t mode){
	platform_dtm_rf_init(role, mode);
}

void wmbus_link_DTM_gen_payload(uint8_t data_len, uint8_t data_type, uint8_t* payload){
    uint8_t pattern = 0;
    payload[0] = data_len;
    // get the pattern
    switch(data_type)
    {
        case PAYL_11110000:
            pattern = 0xF0;
            break;
        case PAYL_10101010:
            pattern = 0xAA;
            break;
        case PAYL_ALL_1:
            pattern = 0xFF;
            break;
        case PAYL_ALL_0:
            pattern = 0x00;
            break;
        case PAYL_00001111:
            pattern = 0x0F;
            break;
        case PAYL_01010101:
            pattern = 0x55;
            break;
        default:
            break;
    }
    // fulfill the payload
    memset(&payload[1] , pattern, data_len);

}

void wmbus_link_DTM_tx(uint8_t data_len, uint8_t data_type, uint32_t count, uint32_t interval){
	uint8_t payload[256];
	wmbus_link_DTM_gen_payload(data_len, data_type, payload);
	dump_byte(payload, data_len+1);

	while (count--){
		debug_print(".");
		platform_rf_tx_frame(payload, data_len+1);
		wise_tick_delay_ms(interval);
	}
}


void wmbus_link_DTM_rx(uint8_t on){
	if(on){
	    platform_rf_start_rx();
    }
    else{
		platform_rf_stop_rx();
    }
}




