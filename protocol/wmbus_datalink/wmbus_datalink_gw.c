#include <stdio.h>
#include <stdlib.h>
#include "wmbus_datalink_generic.h"
#include "wmbus_datalink_fsm.h"
#include "wmbus_datalink_dll.h"
#include "wise_gpio_api.h"
#include "platform_intf_rf.h"


#include "wise.h"
#include "wise_tick_api.h"
extern int8_t scheduleId;
extern int8_t Rx_scheduleId;
extern int8_t Tx_scheduleId;
extern int8_t FAC_scheduleId;


extern uint8_t g_event;
extern uint8_t Rx_g_event;
//extern uint8_t FAC_g_event;
WMBUS_event_t FAC_GW_g_event = {0};

extern uint8_t tRO;
extern uint8_t tRO_min;
extern uint8_t tRO_max;
extern uint32_t tTxd;
extern uint32_t tTO;
extern uint32_t tDEC;
extern uint32_t delay_IR;
extern uint32_t delay_NKE;


/* APP decides GW to send out request or not */
uint8_t flag_GW_request = 1;
uint8_t flag_ACC_DMD = 0;
uint8_t flag_ACK_for_ACC_DMD = 0;
WMBUS_function_code_t real_func_code = WMBUS_FUNCTION_SND_UD;

//This test compile flag is local
//#define TEST_TX_DIRECTLY

#include "wmbus_datalink_ring_buffer.h"
uint8_t wmbus_read_data[EACH_SIZE];
uint16_t wmbus_read_length;
extern wmbus_ring_buffer_t rb;
extern wmbus_ring_buffer_t* rb_p;
extern uint8_t wmbus_read_last_index;

#include "wmbus_datalink_connection.h"

#include "wmbus_datalink_dbg_msg_buf.h"

extern WMBUS_dll_header_t Rx_DLL_HDR;
extern WMBUS_ell_short_header_t Rx_ELL_HDR ;
extern WMBUS_stl_header_t Rx_STL_HDR;

extern WMBUS_dll_header_t Tx_DLL_HDR;
extern WMBUS_ell_short_header_t Tx_ELL_HDR ;
extern WMBUS_stl_header_t Tx_STL_HDR;
extern WMBUS_ltl_header_t Tx_LTL_HDR;

extern WMBUS_whitelist_t *wmbus_whitelist_entry;

extern t_WMBUS_Config WMBUS_config;

void gw_back_standby(void){
    WMBUS_config.sub_state = SUBSTATE_GW_STANDBY;

    WMBUS_DBG_MSG_PRINTF("Remove ID: 0x%4x from connection table\n", Rx_DLL_HDR.address.dev_id);
    wmbus_link_remove_connection(Rx_DLL_HDR.address.dev_id);
    
    //RF Rx to wait packet from Meter
    platform_rf_start_rx();

    wmbus_link_dump_dbg_msg(&wmbus_dbg_msg_buffer);
    wmbus_link_clear_dbg_msg(&wmbus_dbg_msg_buffer);
}

//#define WMBUS_MEAS_TIMING

void gw_handle_fsm(uint8_t trigger_event){
    /* Error handling */
    if(trigger_event == WMBUS_RX_ERROR){
        platform_rf_start_rx();
        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_ERROR, "Rx error, so re-open Rx to keep going\n");

		wmbus_link_dump_dbg_msg(&wmbus_dbg_msg_buffer);
		wmbus_link_clear_dbg_msg(&wmbus_dbg_msg_buffer);
        return;
    }

//This Rx loop is for testing purpose
#if 0
    if(trigger_event == WMBUS_RX_DONE){
        printf("Test!!!SUBSTATE_GW_STANDBY receive packet: 0x%x\n", Rx_DLL_HDR.c_field.detailed.function_code);    //javi
        /* Parsing Rx packet parameters */
        wmbus_link_api_parsing_packet();

        wmbus_link_api_notify_data2APP();    //javi
        //WMBUS_config.sub_state = SUBSTATE_GW_STANDBY;
        platform_rf_start_rx();
        return;
    }
#endif

	switch(WMBUS_config.sub_state){
#ifdef WMBUS_MEAS_TIMING
		case W4_MEAS_TIME_TX:
			if(trigger_event == WMBUS_TX_DONE){
				WMBUS_config.sub_state = SUBSTATE_GW_STANDBY;

				//RF Rx to wait packet from Meter
				platform_rf_start_rx();
			}
		break;

#endif	
		case SUBSTATE_GW_STANDBY:
			if(trigger_event == WMBUS_RX_DONE){
//wise_gpio_toggle(TODO);   //javi
				WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "SUBSTATE_GW_STANDBY\n");   //javi

#ifdef WMBUS_MEAS_TIMING
				WMBUS_config.sub_state = W4_MEAS_TIME_TX;
				wmbus_link_api_gen_packet(NULL, 0);
	#ifdef TEST_TX_DIRECTLY
				wmbus_link_tx_packet_directly();
	#else
				Tx_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tRO), wmbus_link_syncTxProc, NULL );
	#endif	
				break;
#endif

				/* Parsing and valid Rx packet */
				if(wmbus_link_api_parsing_packet()){
					WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_ERROR, "The received packet is invalid, so ignore it and back to GW_STANDBY state\n");

                    gw_back_standby();

					break;
				}
		
				wise_schlr_remove(FAC_scheduleId);

#ifndef TEST_TX_DIRECTLY
				Tx_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tRO), wmbus_link_syncTxProc, NULL );
#endif

                //Received the retry packet
                if(Rx_DLL_HDR.c_field.detailed.primary == 0){
					WMBUS_config.sub_state = W4_PKT_TX;
#ifdef TEST_TX_DIRECTLY
					wmbus_link_tx_packet_directly();
#endif			

                    /* Shall think to send NKE or retry last packet */
#if 1
                    //javi. For testing
                    printf("Receiving not expected!!! c field:0x0x, ID:0x%x\n", Rx_DLL_HDR.c_field.detailed.function_code, Rx_DLL_HDR.address.dev_id);
                    wmbus_link_set_primary(1);
                    wmbus_link_set_func_code(WMBUS_FUNCTION_SND_NKE);
                    wmbus_link_set_FCB(0);
                    wmbus_link_api_gen_packet(NULL, 0);
                    printf("For testing to send out NKE!!!\n");
                    //javi. For testing
#else

					WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_ERROR, "Received the retry packet, so send out the last packet\n");
#endif
					break;
                }

                switch(Rx_DLL_HDR.c_field.detailed.function_code){
                    case WMBUS_FUNCTION_SND_NR:
                    case WMBUS_FUNCTION_ACC_NR:
                        if (wmbus_link_mode_is_unidirection(wmbus_link_get_mode())) {
                            flag_GW_request = 0;
                        }
                        else{
                            /* This is special case. GW give a chance for Meter to send out more data */
                            flag_GW_request = 1;
                        }

                        if(flag_GW_request){
                            WMBUS_config.sub_state = W4_PKT_TX;

                            /* GW received the MTR packet to trigger new session */
                            wmbus_link_set_primary(1);
                            wmbus_link_check_FCV(wmbus_link_get_func_code());

                            /* Backend decide to send out packet type and content */
                            //configure function code and ci-field and write content into Tx buffer
                            if(wmbus_link_get_func_code() == WMBUS_FUNCTION_SND_NKE){
                                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "The func_code: 0x%x is invalid, so reset to real_func_code:0x%x\n", wmbus_link_get_func_code(), real_func_code);
                                wmbus_link_set_func_code(real_func_code);
                            }
                            else{
                                real_func_code = wmbus_link_get_func_code();
                                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Set real_func_code=0x%x\n", real_func_code);	//javi
                            }

                            //EN 13757-4: 2019 Table 34
                            //If the request function code is REQ_UD1 or REQ_UD2, they contain no application data
                            if((wmbus_link_get_func_code() == WMBUS_FUNCTION_REQ_UD1) || (wmbus_link_get_func_code() == WMBUS_FUNCTION_REQ_UD2)){
                                wmbus_link_api_gen_packet(NULL, 0);
                            }
                            else{
                                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "GW check the ring buffer\n");  //javi
                                if(wmbus_link_ring_buffer_read(wmbus_read_data, &wmbus_read_length)){
                                    wmbus_link_api_gen_packet(wmbus_read_data, wmbus_read_length);
                                    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Raw data from ring buffer tail: %d\n", rb_p->tail);  //javi
                                }
                                else{
                                    wmbus_link_api_gen_packet(NULL, 0);
                                }
                            }
                            
                            /* Set RF Tx to send out packet after tRO */
                            //When GW receive packet then wait tRO to start Tx
                            //the callback function to call wise_radio_tx_frame(defRadioIntf, actChannel[defRadioIntf], tx_buffer, tx_length);
//!!!.javi
#ifdef TEST_TX_DIRECTLY
							wmbus_link_tx_packet_directly();
#endif
                            //Tx_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tRO), wmbus_link_syncTxProc, NULL );
                        }
                        else{
                            wise_schlr_remove(Tx_scheduleId);

                            WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Unidirection mode. No request need to be sent by GW.\n");
                            WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "So notify application then stay in SUBSTATE_GW_STANDBY\n");

							wmbus_link_api_notify_data2APP();

                            gw_back_standby();
                        }
                        break;
                    case WMBUS_FUNCTION_ACC_DMD:
                        WMBUS_config.sub_state = W4_PKT_TX;

                        flag_ACC_DMD = 1;

                        wmbus_link_clear_flow_control_setting();

                        wmbus_link_set_func_code(WMBUS_FUNCTION_ACK);
                        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "GW got ACC_DMD,  real_func_code=0x%x\n", real_func_code);

                         //When GW receive the ACC_DMD from Meter, GW will be secondary station to send ACK
                        wmbus_link_set_primary(0);

                        wmbus_link_api_gen_packet(NULL, 0);

                        /* Set RF Tx to send out packet after tRO */
                        //When GW receive packet then wait tRO to start Tx
                        //the callback function to call wise_radio_tx_frame(defRadioIntf, actChannel[defRadioIntf], tx_buffer, tx_length);
//!!!.javi
#ifdef TEST_TX_DIRECTLY
						wmbus_link_tx_packet_directly();
#endif

                        //Tx_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tRO), wmbus_link_syncTxProc, NULL );
                        break;
                    case WMBUS_FUNCTION_SND_IR:
                        WMBUS_config.sub_state = W4_PKT_TX;

						WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Received SND_IR packet from Meter\n");

                        /* Registration process */
                        //check device exist or not
                        //if yes, go ahead, else, back to standby
                        WMBUS_Address dev_info;
                        dev_info.dev_id = Rx_DLL_HDR.address.dev_id;
                        dev_info.manuf = Rx_DLL_HDR.address.manuf;
                        dev_info.version = Rx_DLL_HDR.address.version;
                        dev_info.dev_type = Rx_DLL_HDR.address.dev_type;
                        //if(wmbus_link_find_connection(&request_connection)){
                        if(wmbus_link_find_connection_by_id(dev_info.dev_id)){
                        	/* Not back to standby directly and send out the response, becasue Meter may not receive CNF_IR then retry */
                            WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "The device(ID: 0x%x) had been existed in connection table\n", dev_info.dev_id);
                        }
                        else{
                            wmbus_link_add_connection(&dev_info);
                            WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Add new device(ID: 0x%x)into connection table: 0x%x\n", dev_info.dev_id, wmbus_link_find_connection_by_id(Rx_DLL_HDR.address.dev_id));
                        }

                        /* Even if GW send out CNF_IR to confirm the SND_IR from Meter and add the Meter into the connection table.
                            Meter may miss and not receive the CNF_IR, so Meter will resend SND_IR.
                            Therefore, GW should response CNF_IR every time.
                        */



                        /* Store the time of received SND_IR then send the SND_NKE after random 5-25 seconds */
                        //Move that sending the SND_NKE action after sending out the CNF_IR in next step.

                        //Generate CNF_IR packet
                        wmbus_link_clear_flow_control_setting();
                        wmbus_link_set_func_code(WMBUS_FUNCTION_CNF_IR);
                        wmbus_link_api_gen_packet(NULL, 0);

                        /* Set RF Tx to send out packet after tRO */
                        //When GW receive packet then wait tRO to start Tx
//!!!.javi
#ifdef TEST_TX_DIRECTLY
						wmbus_link_tx_packet_directly();
#endif

                        //Tx_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tRO), wmbus_link_syncTxProc, NULL );
                        break;
                    default:
                        printf("GW receive wrong packet, so restart RF Rx\n"); //javi

                        //RF Rx to wait packet from Meter
                        platform_rf_start_rx();
                        break;

                }
			}
			break;
            
		case W4_PKT_TX:
			if(trigger_event == WMBUS_TX_DONE){
#if WMBUS_SUPPORT_SILABS
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "GW - WMBUS_TX_DONE, Tx:0x%x(0x%x), Rx:0x%x(0x%x)\n", Tx_DLL_HDR.c_field.detailed.function_code, Tx_STL_HDR.access_number, Rx_DLL_HDR.c_field.detailed.function_code, Rx_STL_HDR.access_number);   //javi
#else
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "GW - WMBUS_TX_DONE, Tx:0x%x, ACC(ELL:=0x%x, LTL=0x%x), Rx:0x%x, ACC(ELL=0x%x, STL=0x%x)\n", 
                //Tx_DLL_HDR.c_field.detailed.function_code, Tx_ELL_HDR.access_number, Tx_LTL_HDR.access_number, Rx_DLL_HDR.c_field.detailed.function_code, Rx_ELL_HDR.access_number, Rx_STL_HDR.access_number);
                wmbus_link_get_func_code(), wmbus_link_get_access_number(), wmbus_link_get_access_number_tpl(), Rx_DLL_HDR.c_field.detailed.function_code, Rx_ELL_HDR.access_number, Rx_STL_HDR.access_number);
#endif
				/* both the function code of WMBUS_FUNCTION_ACK and WMBUS_FUNCTION_SND_NKE is 0, so in GW role will cause confusion */
                //if( (Tx_DLL_HDR.c_field.detailed.function_code == WMBUS_FUNCTION_ACK) && (Rx_DLL_HDR.c_field.detailed.function_code == WMBUS_FUNCTION_ACC_DMD)){
                if(flag_ACC_DMD){
                    flag_ACC_DMD = 0;

                    //printf("Received ACC-DMD then sent out ACK\n"); //javi
                    /* Check whether ACC-DMD special case or not */
                    if(flag_ACK_for_ACC_DMD){   //Had send out request for ACC_DMD
                        flag_ACK_for_ACC_DMD = 0;
                        
                        WMBUS_config.sub_state = W4_RSP_RX;

                        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Configure  tTO(FAC Timeout) for Rx timeout\n");  //javi
                        /* configure timer tTO(FAC Timeout) to send out response if Meter receives the data request from GW */
                        wise_schlr_remove(FAC_scheduleId);

                        //FAC_g_event = WMBUS_FAC_TIMER;

                        FAC_GW_g_event.event = WMBUS_FAC_TIMER;
                        FAC_GW_g_event.device_id = Rx_DLL_HDR.address.dev_id;
                        
                        //FAC_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tTO), wmbus_link_syncTimeoutProc, &FAC_g_event );
                        FAC_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tTO), wmbus_link_syncTimeoutProc, &FAC_GW_g_event );

                        platform_rf_start_rx();    //javi
                    }
                    else{   //Receive ACC_DMD and hanle it.
                        if (wmbus_link_ring_buffer_is_empty()) {
                            flag_GW_request = 0;
                        }
                        else{
                            flag_GW_request = 1;
                        }

                        /* configure GW back to primary */
                        wmbus_link_set_primary(1);

                        /* restore the function code */
                        //printf("real_func_code=0x%x\n", real_func_code); //javi
                        wmbus_link_set_func_code(real_func_code);
                        wmbus_link_check_FCV(wmbus_link_get_func_code());

                        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Set func code as real_func_code=0x%x, FCV=%d, flag_GW_request=%d\n", real_func_code, wmbus_link_get_FCV(), flag_GW_request); //javi

                        if(flag_GW_request){
                            WMBUS_config.sub_state = W4_PKT_TX;

                            flag_ACK_for_ACC_DMD = 1;

                            WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Prepare to send out the request without delay\n");

                            /* restore the function code */
//                            printf("real_func_code=0x%x\n", real_func_code); //javi
//                            wmbus_link_set_func_code(real_func_code);

                            /* Here is special case, GW send out request after ACK immedicately */

                            //TODO: Retrieve data to send and maybe no data to send empty packet
                            //TODO: send out packet after tRO 
                            //wmbus_link_api_gen_packet(staticData_1, staticData_1_size);    //replaced by ring buffer
                            if(wmbus_link_ring_buffer_read(wmbus_read_data, &wmbus_read_length)){
                                wmbus_link_api_gen_packet(wmbus_read_data, wmbus_read_length);
                                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "access no=0x%x, get data from ring buffer tail: %d\n", wmbus_link_get_access_number(), rb_p->tail);  //javi
                            }
                            else{
                                wmbus_link_api_gen_packet(NULL, 0);
                            }

#if 0 //javi.test
                            //TODO: send out the request without delay
                            //wmbus_link_api_gen_packet(staticData_1, staticData_1_size);    //replaced by ring buffer
                            if(wmbus_link_ring_buffer_read(&rb, wmbus_read_data, &wmbus_read_length)){
                                wmbus_link_api_gen_packet(wmbus_read_data, wmbus_read_length);
                            }
                            else{
                                wmbus_link_api_gen_packet(NULL, 0);
                            }
#endif
#ifndef TEST_TX_DIRECTLY
							Tx_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tRO), wmbus_link_syncTxProc, NULL );

#else
							wmbus_link_tx_packet_directly();
#endif

                            break;  //break in this special case
                        }
                        else{
                            //printf("No request need to be sent, so return to SUBSTATE_GW_STANDBY\n");
                            WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "No request need to be sent, so return to SUBSTATE_GW_STANDBY\n");
                            wmbus_link_clear_flow_control_setting();

                            gw_back_standby();
                        }
                    }
                }
                //else if(Tx_DLL_HDR.c_field.detailed.function_code == WMBUS_FUNCTION_SND_NKE){
                else if(wmbus_link_get_func_code() == WMBUS_FUNCTION_SND_NKE){
                    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "real_func_code=0x%x\n", real_func_code);	//javi

                    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Sent out SND-NKE then return to SUBSTATE_GW_STANDBY\n");

                    wmbus_link_clear_flow_control_setting();

                    /* !!! Handle then notify the data, and decrypt if necessary here !!!*/
                    wmbus_link_api_notify_data2APP();

#ifdef WMBUS_GW_PREENCRYPTION
                    wmbus_link_set_func_code(real_func_code);   //javi
                    //case WMBUS_FUNCTION_RSP_UD:
                    wmbus_link_plus_one_access_number();

                    //TODO: this should be removed the correct APP layler
                    //Maybe, if fragment, TPL access number do not pluse one 
                    wmbus_link_plus_one_access_number_tpl();

                    wmbus_link_GW_pre_encryption_clean();



//#ifdef WMBUS_DEMO
#if 0
                    //Change data value for demo
                    staticData_2[4] ++;
                    wmbus_link_GW_pre_encryption(Rx_DLL_HDR.address.dev_id, staticData_2, 5);
                    staticData_2[4] ++;
                    wmbus_link_GW_pre_encryption(Rx_DLL_HDR.address.dev_id, staticData_2, 5);
WMBUS_DBG_MSG_PRINTF("staticData_2[4]=0x%x\n", staticData_2[4]);  //javi
#endif
#endif

                    gw_back_standby();

					/* support multi-connection */
					wmbus_link_set_state2WL(Rx_DLL_HDR.address.dev_id);

                    //Avoid the NKE in the register procedure to read invalid connection table, so break here 
					break;
                    
                }
                //else if(Tx_DLL_HDR.c_field.detailed.function_code == WMBUS_FUNCTION_CNF_IR){
                else if(wmbus_link_get_func_code() == WMBUS_FUNCTION_CNF_IR){
                    WMBUS_config.sub_state = W4_PKT_TX;

                    /* Figure E.2 - Installation timing: The pakcet content of SND-NKE will be generated after sending out CNF_IR packet */
                    /* Set RF Tx to send out SND_NKE after random delay 5~25 seconds*/
                    wmbus_link_set_primary(1);
                    wmbus_link_set_func_code(WMBUS_FUNCTION_SND_NKE);
                    wmbus_link_set_FCB(0);                    
                    wmbus_link_api_gen_packet(NULL, 0);

					WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "will send SND_NKE after delay_NKE=%d\n", delay_NKE);
                    /* Setting a timer with random 5-25 seconds to send the SND_NKE */
                    Tx_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(delay_NKE), wmbus_link_syncTxProc, NULL );

                    //dump current connection table
                    //wmbus_link_dump_connection_table();
                }
                else{
                    WMBUS_config.sub_state = W4_RSP_RX;

                    /* configure timer tTO(FAC Timeout) to send out response if Meter receives the data request from GW */
                    //FAC_g_event = WMBUS_FAC_TIMER;
                    
                    FAC_GW_g_event.event = WMBUS_FAC_TIMER;
                    FAC_GW_g_event.device_id = Rx_DLL_HDR.address.dev_id;

                    //FAC_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tTO), wmbus_link_syncTimeoutProc, &FAC_g_event );
                    FAC_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tTO), wmbus_link_syncTimeoutProc, &FAC_GW_g_event );
					WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "schedule FAC_TIMER (tTO=%d) then W4_RSP_RX\n", tTO);
                    //WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "event=%d, id=0x%x, FAC_scheduleId=%d\n", FAC_GW_g_event.event, FAC_GW_g_event.device_id, FAC_scheduleId);

#ifdef WMBUS_GW_PREENCRYPTION
					WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "current rb_p->tail: 0x%d and check next data to pre-encrypt\n", rb_p->tail);   //javi
                    wmbus_link_GW_next_pre_encryption(Rx_DLL_HDR.address.dev_id);
#endif
                    platform_rf_start_rx();    //javi
                }
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "After Tx done,  Store WMBUS_config.sub_state=%d\n", WMBUS_config.sub_state);
                /* support multi-connection */
                wmbus_link_set_state2WL(Rx_DLL_HDR.address.dev_id);

                //It is free after sending out packet.
                /* !!! Handle then notify the data, and decrypt if necessary here !!!*/
                wmbus_link_api_notify_data2APP();
                
                //printf("WMBUS_config.sub_state: %d\n", WMBUS_config.sub_state); //javi

                wmbus_link_dump_dbg_msg(&wmbus_dbg_msg_buffer);
                wmbus_link_clear_dbg_msg(&wmbus_dbg_msg_buffer);
			}
			break;

        /* Because WMBUS_FUNCTION_ACC_DMD and WMBUS_FUNCTION_RSP_UD have duplicated value
        , move ACK and RSP_UD to default case
        */
		case W4_RSP_RX:
            /* FAC timeout(tTO) */
            if(trigger_event == WMBUS_FAC_TIMER){            
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_ERROR, "FAC timeout, so do nothing to standby sub-state\n");
                wmbus_link_clear_flow_control_setting();

                gw_back_standby();

                /* support multi-connection */
                wmbus_link_set_state2WL(Rx_DLL_HDR.address.dev_id);
            }
            else if(trigger_event == WMBUS_RX_DONE){
				/* Parsing and valid Rx packet */
				if(wmbus_link_api_parsing_packet()){
					WMBUS_config.sub_state = W4_RSP_RX; //this maybe not necessary
					
					WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "The received packet is invalid, so ignore it and back to W4_RSP_RX state\n");
					
					wmbus_link_dump_dbg_msg(&wmbus_dbg_msg_buffer);
					wmbus_link_clear_dbg_msg(&wmbus_dbg_msg_buffer);
					
					/* RF Rx to wait packet from Meter */
					platform_rf_start_rx();
					break;
				}

                wise_schlr_remove(FAC_scheduleId);

#ifndef TEST_TX_DIRECTLY
				Tx_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tRO), wmbus_link_syncTxProc, NULL );	//javi
#endif

                WMBUS_config.sub_state = W4_PKT_TX;

                if(Rx_DLL_HDR.c_field.detailed.function_code == WMBUS_FUNCTION_NACK){
                    /* retry the last packet */
                    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "GW received the NACK, so retry the last packet\n");

                    /* set tRO timer to Tx */
                    //TODO: retry the last packet and this function shall be replaced 
                    //by scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tRO), wmbus_link_syncTxProc, NULL );
                    //TODO: all wmbus_link_tx_packet_directly() should be removed
                    //wmbus_link_tx_packet_directly();
                }
                //else if(wmbus_link_get_access_number() != Rx_STL_HDR.access_number){
                //else if(wmbus_link_get_access_number() != Rx_ELL_HDR.access_number){
                else if(!wmbus_link_gw_check_access_number()){
                    /* Access number is not correct, so retry the last packet*/
                    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_ERROR, "Access number is not correct(acc=0x%x, Rx acc=0x%x, Rx TPL acc=0x%x), so retry\n", wmbus_link_get_access_number(), Rx_ELL_HDR.access_number, Rx_STL_HDR.access_number);

                    //TODO: retry the last packet
                    //wmbus_link_tx_packet_directly();
                }
                else if(Rx_DLL_HDR.c_field.detailed.fcv_dfc){
//                    WMBUS_config.sub_state = W4_PKT_TX;

                    /* Meter is overflow, so send the empty packet */
                    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_ERROR, "Meter is overflow, so send empty packet\n");

                    //TODO: send out the empty packet after tRO
                    wmbus_link_api_gen_packet(NULL, 0);
                }
                else{
                    //case WMBUS_FUNCTION_ACK:
                    //case WMBUS_FUNCTION_RSP_UD:
                    wmbus_link_plus_one_access_number();

                    //TODO: this should be removed the correct APP layler
                    //Maybe, if fragment, TPL access number do not pluse one 
                    wmbus_link_plus_one_access_number_tpl();

//                    printf("Received ACK or RSP_UD packet[%d] from Meter, fcb_acd=%d, fcv_dfc =%d\n", Rx_DLL_HDR.c_field.detailed.function_code, Rx_DLL_HDR.c_field.detailed.fcb_acd, Rx_DLL_HDR.c_field.detailed.fcv_dfc);  //javi
//                    printf("FCB=%d, FCV =%d\n", wmbus_link_get_FCB(), wmbus_link_get_FCV());  //javi

                    if(wmbus_link_get_FCV()){
                        wmbus_link_toggle_FCB();
//                        printf("~FCB=%d, FCV =%d\n", wmbus_link_get_FCB(), wmbus_link_get_FCV());  //javi
                    }

                    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "rb_p->tail=%d, wmbus_read_last_index=%d\n", rb_p->tail, wmbus_read_last_index);  //javi
                    /* Receive the packet from GW, remove the last sent out data */
                    if(rb_p->tail == wmbus_read_last_index){
                        wmbus_link_ring_buffer_remove();
                        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Receive the packet from Meter, as ACK, remove the last sent out data\n");  //javi
                    }

                    /* Check the ring buffer empty or not? */
                    if (wmbus_link_ring_buffer_is_empty()) {
                        flag_GW_request = 0;
                    }
                    else{
                        flag_GW_request = 1;
                    }

                    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "flag_GW_request=%d, Rx fcb_acd =%d\n", flag_GW_request, Rx_DLL_HDR.c_field.detailed.fcb_acd);  //javi
                    /* 1. GW want to request or 2. Meter has more data */
                    if(flag_GW_request ||Rx_DLL_HDR.c_field.detailed.fcb_acd){
                        /* Backend decide to send out whick type packet. */
                        wmbus_link_check_FCV(wmbus_link_get_func_code());
                        //Now, GW should be primary so may not necessary to configure it again.
                        //wmbus_link_set_primary(1);

                        //TODO: Retrieve data to send and maybe no data to send empty packet
                        //TODO: send out packet after tRO 
                        //wmbus_link_api_gen_packet(staticData_1, staticData_1_size);    //replaced by ring buffer
                        if(wmbus_link_ring_buffer_read(wmbus_read_data, &wmbus_read_length)){
                            wmbus_link_api_gen_packet(wmbus_read_data, wmbus_read_length);
                            WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "in W4_RSP_RX and Rx done, send out the pre-encryption data from ring buffer tail: %d\n", rb_p->tail);  //javi
                            WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "access no=0x%x, get data from ring buffer tail: %d\n", wmbus_link_get_access_number(), rb_p->tail);  //javi
                        }
                        else{
                            WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Prepare empty packet\n");  //javi
#ifdef WMBUS_GW_PREENCRYPTION
                            WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "However, pre-encryption should have prepared the NULL packet in advance.\n");  //javi
#else
                            wmbus_link_api_gen_packet(NULL, 0);
#endif
                        }
                    }
                    else{
                        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "No request need to be sent, so send SND_NKE to finish this session\n");   //javi
                        wmbus_link_set_primary(1);
                        wmbus_link_set_func_code(WMBUS_FUNCTION_SND_NKE);
                        wmbus_link_set_FCB(0);
                        //TODO: send out the empty packet after tRO
                        /* There are two conditions to check for NKE so can not be pre-gen and must gen at once */
                        wmbus_link_api_gen_packet(NULL, 0);
                    }
                    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Packet is ready to send\n");
                }

                /* Set RF Tx to send out packet after tRO */
                //When GW receive packet then wait tRO to start Tx
                //scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tRO), wmbus_link_syncTxProc, NULL );
                //the callback function to call wise_radio_tx_frame(defRadioIntf, actChannel[defRadioIntf], tx_buffer, tx_length);

#ifdef TEST_TX_DIRECTLY
				wmbus_link_tx_packet_directly();
#endif
//!!!.javi
                //Tx_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tRO), wmbus_link_syncTxProc, NULL );
            }
			break;

		default:
			break;
	}
}


