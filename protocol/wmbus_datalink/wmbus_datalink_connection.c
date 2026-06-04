#include "wmbus_datalink_connection.h"
#include <stdio.h>
#include <string.h>

#include "wmbus_datalink_dll.h"
#include "wmbus_datalink_api.h"

#include "wmbus_datalink_dbg_msg_buf.h"

wmbus_connection_table_t connection_table;
wmbus_connection_table_t *table_p = &connection_table;

extern wmbus_connection_t* connection_p;
extern wmbus_ring_buffer_t rb;
extern wmbus_ring_buffer_t* rb_p;


void wmbus_link_init_connection_table(uint16_t max_connections, uint16_t ring_buffer_max, uint16_t buffer_max_len)
{
    table_p->count = 0;
    table_p->max_connections = max_connections;
    table_p->ring_buffer_max = ring_buffer_max;
    table_p->buffer_max_len = buffer_max_len;

	//printf("sizeof(wmbus_connection_t)=%d, sizeof(wmbus_ring_buffer_t)=%d\n", sizeof(wmbus_connection_t), sizeof(wmbus_ring_buffer_t));	//javi

    // calloc init connections
    table_p->connections = (wmbus_connection_t *)calloc(max_connections, sizeof(wmbus_connection_t));
    if (!table_p->connections) {
        printf("calloc failed: connections\n");
        return;
    }

    for (uint16_t i = 0; i < max_connections; i++) {
        // alloc tx_queue.buffer
        table_p->connections[i].tx_queue.buffer = (uint8_t **)calloc(ring_buffer_max, sizeof(uint8_t *));
        if (!table_p->connections[i].tx_queue.buffer) {
            printf("calloc failed: tx_queue.buffer\n");
            return;
        }

        for (uint16_t j = 0; j < ring_buffer_max; j++) {
            table_p->connections[i].tx_queue.buffer[j] = (uint8_t *)calloc(buffer_max_len, sizeof(uint8_t));
            if (!table_p->connections[i].tx_queue.buffer[j]) {
                printf("calloc failed: tx_queue.buffer[%d]\n", j);
                return;
            }
        }

        // lengths
        table_p->connections[i].tx_queue.lengths = (uint16_t *)calloc(ring_buffer_max, sizeof(uint16_t));
        if (!table_p->connections[i].tx_queue.lengths) {
            printf("calloc failed: tx_queue.lengths\n");
            return;
        }

        // rx_buffer
        table_p->connections[i].rx_buffer = (uint8_t *)calloc(buffer_max_len, sizeof(uint8_t));
        if (!table_p->connections[i].rx_buffer) {
            printf("calloc failed: rx_buffer\n");
            return;
        }

        // tx_in_flight_buffer
        table_p->connections[i].tx_in_flight_buffer = (uint8_t *)calloc(buffer_max_len, sizeof(uint8_t));
        if (!table_p->connections[i].tx_in_flight_buffer) {
            printf("calloc failed: tx_in_flight_buffer\n");
            return;
        }

#if 1
		//Check region RAM overflowed with stack or not
		printf("&table_p->connections[%d]: 0x%x, rb_p: 0x%x\n", i, &table_p->connections[i], &table_p->connections[i].tx_queue);	//javi
		for (uint16_t k = 0; k < ring_buffer_max; k++) {
			printf("conn[%d] address of tx queue[%d]: 0x%x, buffer: 0x%x\n", i, k, &table_p->connections[i].tx_queue.buffer[k], table_p->connections[i].tx_queue.buffer[k]);
        }
		printf("conn[%d] rx_buffer: 0x%x\n", i, table_p->connections[i].rx_buffer);
		printf("conn[%d] tx_in_flight_buffer: 0x%x\n", i, table_p->connections[i].tx_in_flight_buffer);
#endif
    }
}


bool wmbus_link_add_connection(WMBUS_Address *dev_info_p) {
    //Is the connection full?
    if (table_p->count >= table_p->max_connections) {
        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_DEBUG, "connection full, table_p->count=%d, table_p->max_connections=%d\n", table_p->count, table_p->max_connections);
        return false;
    }

    //Check the connection exist or not?
    //if (wmbus_link_find_connection(new_conn) != NULL) {
    if (wmbus_link_find_connection_by_id(dev_info_p->dev_id) != NULL) {
        //printf("The device ID:0x%4x had existed\n", dev_info_p->dev_id);
        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "The device ID:0x%4x had existed\n", dev_info_p->dev_id);
        return false;
    }
#if 0	//for test purpose
	static uint8_t diff = 0;
	diff ++;
    new_conn->version += diff; //javi
#endif

	uint8_t available_index = 0;

    for (available_index = 0; available_index < table_p->max_connections; available_index++) {
        if( table_p->connections[available_index].id == 0){
            //WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "available_index of connection table is %d\n", available_index);
            break;
        }
    }

    table_p->connections[available_index].id = dev_info_p->dev_id;
    table_p->connections[available_index].manufacturer = dev_info_p->manuf;
    table_p->connections[available_index].version = dev_info_p->version;
    table_p->connections[available_index].device_type= dev_info_p->dev_type;

    //update connection_p
    connection_p = &table_p->connections[available_index];

	//update the ring buffer in the connecttion table to global rb_p
	rb_p = &table_p->connections[available_index].tx_queue;
    //printf("%s, rb_p=0x%x\n", __func__, rb_p);  //javi

	/* this had been removed */
	//init the ring buffer of every new connection
    //wmbus_link_ring_buffer_init(table_p->ring_buffer_max, table_p->buffer_max_len);

    table_p->count++;

    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Add ID(0x%x), available_index=%d, then count=%d\n", dev_info_p->dev_id, available_index, table_p->count);  //javi
    return true;
}

bool wmbus_link_remove_connection(uint32_t device_id) {
	uint8_t i;
    for (i = 0; i < table_p->max_connections; i++) {
        if(table_p->connections[i].id == device_id) {
            wmbus_connection_t *conn = &table_p->connections[i];
            
            /* clean connection information*/
            conn->id = 0;
            conn->manufacturer= 0;
            conn->version = 0;
            conn->device_type = 0;
            
            /* clean Tx queue ring buffer head/tail index */
            conn->tx_queue.head = 0;
            conn->tx_queue.tail = 0;
            conn->tx_queue.count = 0;
            conn->tx_queue.reserved = 0;
            
            /* clean tx_queue lengths */
            if (conn->tx_queue.lengths)
            {
                memset(conn->tx_queue.lengths, 0, table_p->ring_buffer_max * sizeof(uint16_t));
            }
            
            /* clean tx_queue buffers */
            if (conn->tx_queue.buffer)
            {
                for (uint16_t j = 0; j < table_p->ring_buffer_max; j++)
                {
                    if (conn->tx_queue.buffer[j])
                    {
                        memset(conn->tx_queue.buffer[j], 0, table_p->buffer_max_len);
                    }
                }
            }
            
            conn->rx_length = 0;
            
            /* clean rx_buffer */
            if (conn->rx_buffer)
            {
                memset(conn->rx_buffer, 0, table_p->buffer_max_len);
            }

            conn->tx_in_flight_length = 0;
            
            /* clean tx_in_flight_buffer */
            if (conn->tx_in_flight_buffer)
            {
                memset(conn->tx_in_flight_buffer, 0, table_p->buffer_max_len);
            }

            table_p->count--;
            WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Remove ID(0x%x), index=%d, then count=%d\n", device_id, i, table_p->count);  //javi

            return true;
        }
    }

    //can not find the device to remove
    return false;
}

wmbus_connection_t* wmbus_link_find_connection(wmbus_connection_t *new_conn) {
	uint8_t i;
    //printf("0x%x, 0x%x, 0x%x, 0x%x\n", new_conn->manufacturer, new_conn->id, new_conn->version, new_conn->device_type); //javi

    for (i = 0; i < table_p->max_connections; i++) {
        //printf("i=%d, 0x%x, 0x%x, 0x%x, 0x%x\n", i, table->connections[i].manufacturer, table->connections[i].id, table->connections[i].version, table->connections[i].device_type);   //javi
        if( (table_p->connections[i].manufacturer == new_conn->manufacturer) &&
            (table_p->connections[i].id == new_conn->id) &&
            (table_p->connections[i].version == new_conn->version) &&
            (table_p->connections[i].device_type == new_conn->device_type) 
            ){
            return &table_p->connections[i];
        }
    }

    //not found the device
    return NULL;
}

wmbus_connection_t* wmbus_link_find_connection_by_id(uint32_t id) {
	uint8_t i;
    //printf("%s, rb_p=0x%x\n", __func__, rb_p);  //javi

    for (i = 0; i < table_p->max_connections; i++) {
        if( table_p->connections[i].id == id){
	        connection_p = &table_p->connections[i];
	        rb_p = &connection_p->tx_queue;
            return &table_p->connections[i];
        }
    }

    //not found the device
    return NULL;
}

//only supported for GW
void wmbus_link_find_tx_queue_by_id(uint32_t id){
	wmbus_connection_t* tmp_connection_p;
	tmp_connection_p = wmbus_link_find_connection_by_id(id);
	if(tmp_connection_p){
		rb_p = &tmp_connection_p->tx_queue;
		//printf("%s, rb_p=0x%x\n", __func__, rb_p);  //javi
	}
	else{
        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_DEBUG, "Not find device ID: 0x%x\n", id);  //javi
	}
	return;
}

void wmbus_link_update_tx_queue_ptr(void){
	rb_p = &rb;
    //printf("%s, rb_p=0x%x\n", __func__, rb_p);  //javi

	return;
}

void wmbus_link_clear_connection_table(void){
    if (!table_p || !table_p->connections)
        return;

    table_p->count = 0;

    for (uint16_t i = 0; i < table_p->max_connections; i++)
    {
        wmbus_connection_t *conn = &table_p->connections[i];

        /* clean connection information*/
        conn->id = 0;
        conn->manufacturer= 0;
        conn->version = 0;
        conn->device_type = 0;

        /* clean Tx queue ring buffer head/tail index */
        conn->tx_queue.head = 0;
        conn->tx_queue.tail = 0;
        conn->tx_queue.count = 0;
        conn->tx_queue.reserved = 0;

        /* clean tx_queue lengths */
        if (conn->tx_queue.lengths)
        {
            memset(conn->tx_queue.lengths, 0, table_p->ring_buffer_max * sizeof(uint16_t));
        }

        /* clean tx_queue buffers */
        if (conn->tx_queue.buffer)
        {
            for (uint16_t j = 0; j < table_p->ring_buffer_max; j++)
            {
                if (conn->tx_queue.buffer[j])
                {
                    memset(conn->tx_queue.buffer[j], 0, table_p->buffer_max_len);
                }
            }
        }

        conn->rx_length = 0;

        /* clean rx_buffer */
        if (conn->rx_buffer)
        {
            memset(conn->rx_buffer, 0, table_p->buffer_max_len);
        }

        conn->tx_in_flight_length = 0;
        
        /* clean tx_in_flight_buffer */
        if (conn->tx_in_flight_buffer)
        {
            memset(conn->tx_in_flight_buffer, 0, table_p->buffer_max_len);
        }
    }
}


void wmbus_link_free_connection_table(void){
    if (!table_p || !table_p->connections) return;

    for (uint16_t i = 0; i < table_p->max_connections; i++) {
        // free tx_queue.buffer[j]
        if (table_p->connections[i].tx_queue.buffer) {
            for (uint16_t j = 0; j < table_p->ring_buffer_max; j++) {
                if (table_p->connections[i].tx_queue.buffer[j]) {
                    free(table_p->connections[i].tx_queue.buffer[j]);
                    table_p->connections[i].tx_queue.buffer[j] = NULL;
                }
            }
            free(table_p->connections[i].tx_queue.buffer);
            table_p->connections[i].tx_queue.buffer = NULL;
        }

        // free tx_queue.lengths
        if (table_p->connections[i].tx_queue.lengths) {
            free(table_p->connections[i].tx_queue.lengths);
            table_p->connections[i].tx_queue.lengths = NULL;
        }

        // free rx_buffer
        if (table_p->connections[i].rx_buffer) {
            free(table_p->connections[i].rx_buffer);
            table_p->connections[i].rx_buffer = NULL;
        }

        // free tx_in_flight_buffer
        if (table_p->connections[i].tx_in_flight_buffer) {
            free(table_p->connections[i].tx_in_flight_buffer);
            table_p->connections[i].tx_in_flight_buffer = NULL;
        }
    }

    // free connections
    free(table_p->connections);
    table_p->connections = NULL;
    table_p->count = 0;
    table_p->max_connections = 0;
    table_p->ring_buffer_max = 0;
    table_p->buffer_max_len = 0;
}

void wmbus_link_print_connections(void) {
    printf("WMBus Active Connections: %d\n", table_p->count);
    uint8_t i;
    for (i = 0; i < table_p->count; i++) {
	    wmbus_link_find_tx_queue_by_id(table_p->connections[i].id);
        printf("Meter %d - ID: 0x%x, MFR: 0x%x, version: %d, type: %d, connection_p=0x%x, rb_p=0x%x, \n", 
            i,
            table_p->connections[i].id, table_p->connections[i].manufacturer,
            table_p->connections[i].version, table_p->connections[i].device_type, 
            wmbus_link_find_connection_by_id(table_p->connections[i].id),rb_p );
    }
}

