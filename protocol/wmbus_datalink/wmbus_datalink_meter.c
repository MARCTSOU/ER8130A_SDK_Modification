#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "wmbus_datalink_generic.h"
#include "wmbus_datalink_fsm.h"
#include "wmbus_datalink_dll.h"
#include "wise_gpio_api.h"
#include "platform_intf_rf.h"


#include "wmbus_datalink_ring_buffer.h"
extern uint8_t wmbus_read_data[EACH_SIZE];
extern uint16_t wmbus_read_length;
extern uint8_t wmbus_read_last_index;

extern wmbus_ring_buffer_t* rb_p;

#include "wmbus_datalink_dbg_msg_buf.h"

static uint8_t AccessDemandRetry = 0;
static uint8_t InstallationRetry = 0;

#define RESTORE_FUNC_CODE 1
#if RESTORE_FUNC_CODE
static uint8_t Meter_last_request_func_code = 0;
#endif

extern t_WMBUS_Config WMBUS_config;

extern WMBUS_dll_header_t Tx_DLL_HDR;
extern WMBUS_ell_short_header_t Tx_ELL_HDR;
extern WMBUS_stl_header_t Tx_STL_HDR;
extern WMBUS_dll_header_t Rx_DLL_HDR;
extern WMBUS_ell_short_header_t Rx_ELL_HDR;
extern WMBUS_stl_header_t Rx_STL_HDR;
extern WMBUS_ltl_header_t Rx_LTL_HDR;

//FW timer, scheduler event
#include "wise.h"
#include "api/wise_tick_api.h"
int8_t scheduleId = -1;
int8_t Rx_scheduleId = -1;
int8_t Tx_scheduleId = -1;
int8_t FAC_scheduleId = -1;
int8_t DEC_scheduleId = -1;
int8_t INSTALL_scheduleId = -1;
uint8_t g_event = WMBUS_DUMMY_EVENT;
uint8_t Rx_g_event = WMBUS_DUMMY_EVENT;
uint8_t FAC_g_event = WMBUS_DUMMY_EVENT;
uint8_t DEC_g_event = WMBUS_DUMMY_EVENT;

#if 0
uint8_t tRO = 2;
uint8_t tRO_min = 2;
uint8_t tRO_max = 5;
uint32_t tTxd = 3000;
uint32_t tTO = 25000;
uint32_t tDEC = 120000;
uint32_t delay_IR = 30000;   //Random delay 30~60 sec
uint32_t delay_NKE = 8000;  //Random delay 5~25 sec
#else
//us
uint32_t tRO = 0;   
//uint32_t tRO_min = 2000;    //2ms
uint32_t tRO_min = 1500;    //1500 us
//uint32_t tRO_max = 5500;   //5500 us
//uint32_t tRO_max = 30000;   //30 ms
//uint32_t tRO_max = 50000;   //50 ms
uint32_t tRO_max = 2500000;   //2.5 sec for TI testing

uint32_t tTxD = 3000000;    //3sec
uint32_t tTO = 7000000; //7 sec
//uint32_t tDEC = 5000000; //5 sec
uint32_t tDEC = 10000000; //10 sec

uint32_t delay_IR = 2000000;   //Random delay 30~60 sec
uint32_t delay_NKE = 200000;  //Random delay 5~25 sec
#endif

#if WMBUS_ADJUST_TIME
static uint32_t prev_time_us = 0;
static uint32_t ideal_interval_us = 0;
static int32_t error_accumulator_us = 0;

void timer_adjust_init(uint32_t interval_us) {
    ideal_interval_us = interval_us;
    prev_time_us = 0;
    error_accumulator_us = 0;
    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "timer_adjust_init(), ideal_interval_us=%u\n", ideal_interval_us);   //javi
}
uint32_t timer_adjust_on_tick(uint32_t current_time_us) {
    
    if (prev_time_us == 0) {
        prev_time_us = current_time_us;
        return ideal_interval_us;
    }
    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "timer_adjust_on_tick(), current_time_us=%u, prev_time_us=%u\n", current_time_us, prev_time_us);   //javi


    uint32_t actual_interval = current_time_us - prev_time_us;
    prev_time_us = current_time_us;

    int32_t error = actual_interval - ideal_interval_us;
    error_accumulator_us += error;

    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "actual_interval: %u, ideal_interval_us=%u, error_accumulator_us=%d\n", actual_interval, ideal_interval_us, error_accumulator_us); //javi

    return ideal_interval_us - error_accumulator_us;
}
#endif

void wmbus_link_stop(void){
	printf("stop DEC_scheduleId=%d,  INSTALL_scheduleId=%d, Tx_scheduleId=%d\n", DEC_scheduleId, INSTALL_scheduleId, Tx_scheduleId);//javi

	wise_schlr_remove(DEC_scheduleId);
	wise_schlr_remove(INSTALL_scheduleId);
	wise_schlr_remove(Tx_scheduleId);
}

void meter_handle_install_fsm(uint8_t trigger_event){
	switch(WMBUS_config.sub_state){
		case SUBSTATE_MTR_IDLE:
			if((trigger_event == WMBUS_DEC_TIMER) || (trigger_event == WMBUS_TRIGGER_INSTALL)){
                InstallationRetry= 0;

                WMBUS_config.sub_state = W4_SND_IR_TX;

				wmbus_link_set_func_code(WMBUS_FUNCTION_SND_IR);
                wmbus_link_clear_flow_control_setting();

				WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Prepare SND_IR[%d] pkt to send out\n", wmbus_link_get_func_code());
                
                //Data should be added by user in advance, so this should be removed later.
                //wmbus_link_ring_buffer_write(&rb, staticData_1, staticData_1_size);  //javi
                //wmbus_link_api_gen_packet(staticData_1, staticData_1_size);    //replaced by ring buffer
                if(wmbus_link_ring_buffer_read(wmbus_read_data, &wmbus_read_length)){
                    wmbus_link_api_gen_packet(wmbus_read_data, wmbus_read_length);
                }
                else{
                    wmbus_link_api_gen_packet(NULL, 0);
                }
               
                //send out SND_IR immediately
                wmbus_link_tx_packet_directly();
			}
			break;
		case W4_SND_IR_TX:
			if(trigger_event == WMBUS_TX_DONE){
				WMBUS_config.sub_state = W4_CNF_IR_RX;

				WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "SND_IR_TX done, set Rx window and delay_IR=%d\n", delay_IR);

                /* Set RF Rx(timer) to receive packet*/
                //TODO: timer = tRO min/max
                //1. tRO min to open Rx
                //scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tRO min), wmbus_link_syncRxProc, NULL );
                //the callback function to call platform_rf_start_rx();
                scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tRO_min), wmbus_link_syncRxProc, NULL );
//printf("ID=%d\n", scheduleId);  //javi

                //2. tRO max for Rx timeout
                //g_event = WMBUS_RX_TIMEOUT
                //scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tRO max), wmbus_link_syncTimeoutProc, &g_event );
                Rx_g_event = WMBUS_RX_TIMEOUT;
                Rx_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tRO_max), wmbus_link_syncRxTimeoutProc, &Rx_g_event );
//printf("RxID=%d\n", Rx_scheduleId); //javi


                /* configure timer similar delay_IR to send out next SND_IR if install fail*/
                //TODO: delay_IR = Random delay 30~60 sec should be set when init
                //scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(delay_IR), syncInstallProc, NULL );
                Tx_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(delay_IR), wmbus_link_syncTxProc, NULL );
			}
			break;
		case W4_CNF_IR_RX:
			if(trigger_event == WMBUS_RX_SYNC_WORD){
                /* remove the scheduleId of (tRO max) timer */
				wise_schlr_remove(Rx_scheduleId);
			}

			if(trigger_event == WMBUS_RX_DONE){
				//wmbus_link_api_parsing_packet();
				/* Parsing and valid Rx packet */
				if(wmbus_link_api_parsing_packet()){
                    /* handle it like as (trigger_event == WMBUS_RX_TIMEOUT) ||(trigger_event == WMBUS_RX_ERROR) */
                    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_ERROR, "Rx done at W4_CNF_IR_RX, so will resend the same SND-IR in the Tx buffer  at the pre-configured similar delay_IR, Tx_scheduleId= 0x%x\n", Tx_scheduleId);
                    /* Resend the same SND-IR in the Tx buffer at the pre-configured similar delay_IR */
                    //Therefore, do nothing here.
                
                    WMBUS_config.sub_state = W4_SND_IR_TX;

                    wmbus_link_dump_dbg_msg(&wmbus_dbg_msg_buffer);
                    wmbus_link_clear_dbg_msg(&wmbus_dbg_msg_buffer);
                    break;
				}


                /* Receive the packet from GW, remove the last sent out data */
                //wmbus_link_ring_buffer_remove(&rb);
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Received CNF_IR packet from GW\n");  //javi
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_DEBUG, "ring buffer: rb_p->tail=%d, wmbus_read_last_index=%d\n", rb_p->tail, wmbus_read_last_index);
                if(rb_p->tail == wmbus_read_last_index){
                    wmbus_link_ring_buffer_remove();
                    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Delete the last sent out data\n");  //javi
                }

#if WMBUS_SUPPORT_SILABS
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Parsing the received PKT func_code: 0x%x (0x%x) from GW\n", Rx_DLL_HDR.c_field.detailed.function_code, Rx_STL_HDR.access_number); //javi
#else
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Parsing the received PKT func_code: 0x%x , ACC(ELL:=0x%x, LTL=0x%x) from GW\n", 
                Rx_DLL_HDR.c_field.detailed.function_code, Rx_ELL_HDR.access_number, Rx_LTL_HDR.access_number);
#endif

                if(Rx_DLL_HDR.c_field.detailed.function_code == WMBUS_FUNCTION_CNF_IR){
                    /* remove the next SND_IR schedule event */
                    //remove delay_IR scheduleId
                    wise_schlr_remove(Tx_scheduleId);

#ifdef WMBUS_DEMO_MTR_REGISTER
                    wmbus_link_plus_one_access_number();

                    //TODO: this should be removed the correct APP layler
                    //Maybe, if fragment, TPL access number do not pluse one 
                    wmbus_link_plus_one_access_number_tpl();

                    /* For demo purpose, simulate the different Meter to register by changing device ID */
                    wmbus_link_set_device_ID(wmbus_link_get_device_ID() + 1);	//javi.test

                    /* !!! Handle then notify the data, and decrypt if necessary here !!!*/
                    wmbus_link_api_notify_data2APP();

					WMBUS_config.state = STATE_UNINSTALLED;
					WMBUS_config.sub_state = SUBSTATE_MTR_IDLE;

					WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_DEBUG, "INSTALL_scheduleId=%d\n", INSTALL_scheduleId);
					wmbus_link_dump_dbg_msg(&wmbus_dbg_msg_buffer);
					wmbus_link_clear_dbg_msg(&wmbus_dbg_msg_buffer);
					break;
#endif
                    /* remove the next Install schedule event */
                    wise_schlr_remove(INSTALL_scheduleId);

#if 0 //triggered by user
                    /* set periodic timer daily or monthly */
                    //count periodic timer (hours) to compose timer daily/monthly
                    //TODO: create one indepent callback function to configure the next WMBUS_DEC_TIMER
                    //Note: Not set next WMBUS_DEC_TIMER here to avoid missing => because pure C code not use callback function
                    //So now use callback function to call self
                    DEC_g_event = WMBUS_DEC_TIMER;
                    DEC_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tDEC), wmbus_link_syncTimeoutProc, &DEC_g_event );
#endif
                    wmbus_link_plus_one_access_number();

        			wmbus_link_set_is_installed(1);

                    wmbus_link_set_verify_gw_id(Rx_DLL_HDR.address.dev_id);

                    //TODO: this should be removed the correct APP layler
                    //Maybe, if fragment, TPL access number do not pluse one 
                    wmbus_link_plus_one_access_number_tpl();

                    //Configure to SND_NR as default function code
                    wmbus_link_set_func_code(WMBUS_FUNCTION_SND_NR);

                    /* !!! Handle then notify the data, and decrypt if necessary here !!!*/
                    wmbus_link_api_notify_data2APP();

    				WMBUS_config.state = STATE_STANDBY;
    				WMBUS_config.sub_state = SUBSTATE_MTR_STANDBY;

					WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Meter finsih register process and enter to SUBSTATE_MTR_STANDBY state\n");   //javi

					wmbus_link_dump_dbg_msg(&wmbus_dbg_msg_buffer);
					wmbus_link_clear_dbg_msg(&wmbus_dbg_msg_buffer);
                }
                else{
                    printf("Received function_code[%d] is not WMBUS_FUNCTION_CNF_IR, so keep to scan\n", Rx_DLL_HDR.c_field.detailed.function_code);
                    //Open Rx immediately
                    platform_rf_start_rx();    //javi

    				WMBUS_config.sub_state = W4_CNF_IR_RX;
                }
			}
			else if((trigger_event == WMBUS_RX_TIMEOUT) ||(trigger_event == WMBUS_RX_ERROR)){
				printf("Receive  CNF_IR pkt fail, InstallationRetry=%d\n", InstallationRetry);
                /* Remove the Rx timer handled by FW if Rx fail */
                wise_schlr_remove(Rx_scheduleId);

				/* check retry count */
				if(InstallationRetry < 6){
					InstallationRetry ++;
                    
                    printf("Resend the same SND-IR in the Tx buffer  at the pre-configured similar delay_IR\n");
                    /* Resend the same SND-IR in the Tx buffer at the pre-configured similar delay_IR */
                    //Therefore, do nothing here.

					WMBUS_config.sub_state = W4_SND_IR_TX;
				}
				else{
                    /* remove the next SND_IR schedule event */
                    wise_schlr_remove(Tx_scheduleId);

					WMBUS_config.sub_state = SUBSTATE_MTR_IDLE;
				}
			}
			break;

		default:
			break;
	}
}

void meter_handle_fsm(uint8_t trigger_event){
    /* Handle to unregister by command line */
    if(wmbus_link_get_is_installed() == 0){
        WMBUS_config.state = STATE_UNINSTALLED;
        WMBUS_config.sub_state = SUBSTATE_MTR_IDLE;
        
        g_event = WMBUS_TRIGGER_INSTALL;
        INSTALL_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(5), wmbus_link_syncTimeoutProc, &g_event );
        return;
    }

	switch(WMBUS_config.sub_state){
		case SUBSTATE_MTR_STANDBY:
			if(trigger_event == WMBUS_DEC_TIMER){
				WMBUS_config.sub_state = W4_FRT_PKT_TX;
				WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "SUBSTATE_MTR_STANDBY\n");   //javi
#ifdef WMBUS_DEMO
				/* configure the related timer */
				/* set periodic timer daily or monthly */
				//TODO: count periodic timer (hours) to compose timer monthly
				//Note: Not set next WMBUS_DEC_TIMER here to avoid missing => because pure C code not use callback function
				//So now use callback function to call self
                DEC_g_event = WMBUS_DEC_TIMER;
                DEC_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tDEC), wmbus_link_syncTimeoutProc, &DEC_g_event );
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Demo set DEC_ID=%d\n", DEC_scheduleId); //javi

//#ifndef WMBUS_DEMO_MTR_REGISTER
#if 0
                //Change data value for demo
                staticData_2[4] ++;
                wmbus_link_ring_buffer_write(staticData_2, 5);
                staticData_2[4] ++;
                wmbus_link_ring_buffer_write(staticData_2, 5);
#endif
#endif
                /* reset the flow control related parameters */
                wmbus_link_clear_flow_control_setting();

				AccessDemandRetry = 0;

#if RESTORE_FUNC_CODE
                uint8_t check_func_code = wmbus_link_get_func_code();
                //if((check_func_code ==WMBUS_FUNCTION_SND_NR ) ||(check_func_code == WMBUS_FUNCTION_ACC_NR) ||(check_func_code == WMBUS_FUNCTION_ACC_DMD)){
                //Because the function code of WMBUS_FUNCTION_ACC_DMD = 0x08 is the same with WMBUS_FUNCTION_RSP_UD, that will casue error in judgment
                if((check_func_code ==WMBUS_FUNCTION_SND_NR ) ||(check_func_code == WMBUS_FUNCTION_ACC_NR)){
                    Meter_last_request_func_code = check_func_code;
                    //printf("M_last_req_code=%d~~\n", Meter_last_request_func_code); //javi
                }
#endif
                /* Get the data from application layer */
                /* Data should be added by user in advance, so this should be removed later. */
                //wmbus_link_api_gen_packet(staticData_1, staticData_1_size);    //replaced by ring buffer
                if(wmbus_link_ring_buffer_read(wmbus_read_data, &wmbus_read_length)){
                    /* This is special case.
                      Meter may report information unidirectionally so sends out packet and remove data immedicately.
                    */
                    if (wmbus_link_mode_is_unidirection(wmbus_link_get_mode())) {
                        wmbus_link_ring_buffer_remove();
                    }

                    wmbus_link_api_gen_packet(wmbus_read_data, wmbus_read_length);
                }
                else{
                    wmbus_link_api_gen_packet(NULL, 0);
                }
#if WMBUS_SUPPORT_SILABS
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Prepare to send the first reqest with fun_code=0x%x(0x%x) and CI field=0x%x\n", Tx_DLL_HDR.c_field.detailed.function_code, Tx_STL_HDR.access_number, wmbus_link_get_ci_field());
#else
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Prepare to send the first reqest with fun_code=0x%x, ACC(ELL:=0x%x, STL=0x%x) and CI field=0x%x\n", 
                Tx_DLL_HDR.c_field.detailed.function_code, Tx_ELL_HDR.access_number, Tx_STL_HDR.access_number, wmbus_link_get_ci_field());
#endif
                #if WMBUS_ADJUST_TIME
                timer_adjust_init(tTxD);
                #endif

				/* Set RF Tx related parameters */
                Tx_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(1), wmbus_link_syncTxProc, NULL );
			}
			break;
		case W4_FRT_PKT_TX:
			if(trigger_event == WMBUS_TX_DONE){
				WMBUS_config.sub_state = W4_REQ_PKT_RX;

				/* Set RF Rx(timer) to receive packet*/
                //TODO: timer = tRO min/max
                //1. tRO min to open Rx
                //scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tRO min), wmbus_link_syncRxProc, NULL );
                //the callback function to call platform_rf_start_rx();

                scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tRO_min), wmbus_link_syncRxProc, NULL );
                //scheduleId = wise_schlr_add_single(18, wmbus_link_syncRxProc, NULL ); //javi
//printf("RxonID=%d\n", scheduleId);	//javi
                //2. tRO max for Rx timeout
                //g_event = WMBUS_RX_TIMEOUT
                //scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tRO max), wmbus_link_syncTimeoutProc, &g_event );

                Rx_g_event = WMBUS_RX_TIMEOUT;
                Rx_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tRO_max), wmbus_link_syncRxTimeoutProc, &Rx_g_event );
//printf("RxTOID=%d\n", Rx_scheduleId);	//javi

                /* This first packet is used for trigger session and not retry, 
                but still need set tTxD to send response if GW sends out data request 
                Note: need remove this schedule if not receiving the data request from GW */
                #if WMBUS_ADJUST_TIME
                Tx_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(timer_adjust_on_tick(wise_get_tu()*100)), wmbus_link_syncTxProc, NULL );
                #else
                Tx_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tTxD), wmbus_link_syncTxProc, NULL );
                #endif
//printf("TxID=%d\n", Tx_scheduleId); //javi

				WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Meter sent out the first packet with func_code:0x%x(0x%x)\n", wmbus_link_get_func_code(), wmbus_link_get_access_number());
                //WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Tx DLL func_code=0x%x, Meter_last_request_func_code=0x%x\n", Tx_DLL_HDR.c_field.detailed.function_code, Meter_last_request_func_code);
				WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "set Rx window and schedule next Tx\n");

                //Those start session will not retry, so add access number anyway.
                wmbus_link_plus_one_access_number();

                //TODO: this should be removed the correct APP layler
                //Maybe, if fragment, TPL access number do not pluse one 
                wmbus_link_plus_one_access_number_tpl();
			}
			break;
		case W4_REQ_PKT_RX:
			if(trigger_event == WMBUS_RX_SYNC_WORD){
                /* remove the scheduleId of (tRO max) timer */
				wise_schlr_remove(Rx_scheduleId);
			}
			
			if(trigger_event == WMBUS_RX_DONE){
				//wmbus_link_api_parsing_packet();
				/* Parsing and valid Rx packet */
				if(wmbus_link_api_parsing_packet()){
                    /* handle it like as (trigger_event == WMBUS_RX_TIMEOUT) ||(trigger_event == WMBUS_RX_ERROR) */
                    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Rx done at W4_REQ_PKT_RX, so will re-send the last (ACK/RSP) packet,Tx_scheduleId= 0x%x\n", Tx_scheduleId);
					//this case means SND-NR or ACC-NR then finishs the session.
					WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "SND-NR or ACC-NR not receive request packet from GW, so back to standby state\n");

                    /* remove the scheduleId of tTxD timer schedule event */
                    //Because Meter does not receive data request from GW, remove the schedule event for  responsing
                    //TODO: wise_schlr_remove(scheduleId);
                    wise_schlr_remove(Tx_scheduleId);

                    WMBUS_config.sub_state = SUBSTATE_MTR_STANDBY;

                    wmbus_link_dump_dbg_msg(&wmbus_dbg_msg_buffer);
                    wmbus_link_clear_dbg_msg(&wmbus_dbg_msg_buffer);
                    break;
				}

                /* Receive the packet from GW, remove the last sent out data */
                //wmbus_link_ring_buffer_remove(&rb);
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Receive the FIRST packet from GW\n");  //javi
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_DEBUG, "ring buffer: rb_p->tail=%d, wmbus_read_last_index=%d\n", rb_p->tail, wmbus_read_last_index);
                if(rb_p->tail == wmbus_read_last_index){
                    wmbus_link_ring_buffer_remove();
                    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Delete the last sent out data\n");  //javi
                }

#if WMBUS_SUPPORT_SILABS
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "The received PKT func_code: 0x%x (0x%x)\n", Rx_DLL_HDR.c_field.detailed.function_code, Rx_STL_HDR.access_number); //javi
#else
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "The received PKT func_code: 0x%x , ACC(ELL:=0x%x, LTL=0x%x)\n", 
                Rx_DLL_HDR.c_field.detailed.function_code, Rx_ELL_HDR.access_number, Rx_LTL_HDR.access_number);
#endif

				/* check the packt is ACK responsed for ACC_DMD */
				if(Rx_DLL_HDR.c_field.detailed.function_code == WMBUS_FUNCTION_ACK){	//This ACK is responding to ACC_DMD
					WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "The received ACK is responding to ACC_DMD, so return to SUBSTATE_MTR_STANDBY\n");

                    /* remove the scheduleId of tTxD timer schedule event */
                    //Because back to standby, not resend ACC_DMD
                    wise_schlr_remove(Tx_scheduleId);

                    /* EN 13757-4:2019 Figure E.6 - Access demand */
                    if(Tx_DLL_HDR.c_field.detailed.function_code == WMBUS_FUNCTION_ACC_DMD){
                        wmbus_link_set_func_code(WMBUS_FUNCTION_ACC_NR);
                    }
#if 0
    				/* Set the next periodic timer to send out first packet  then trigger the session*/
                    //TODO: set timer to trigger WMBUS_DEC_TIMER
                    //g_event = WMBUS_DEC_TIMER
                    //scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tDEC), wmbus_link_syncTimeoutProc, &g_event );

    				/* Set the periodic timer to send out first packet  then trigger the session*/
                    //TODO: set timer to trigger WMBUS_DEC_TIMER
#else
                    /* the scheduleId of tDEC timer schedule event will trigger next session*/
#endif
					WMBUS_config.sub_state = SUBSTATE_MTR_STANDBY;

                    wmbus_link_dump_dbg_msg(&wmbus_dbg_msg_buffer);
                    wmbus_link_clear_dbg_msg(&wmbus_dbg_msg_buffer);
				}
				else{	//!ACC_DMD
                    /* How to response? */
                    //1. check the function code of request
                    //2. check tx_buffer with data to send or not

                    //When Meter receive the request from GW, Meter will be secondary station
//                    printf("When Meter receive the request from GW, Meter will be secondary station\n");  //javi
                    wmbus_link_set_primary(0);

				    /* FCV/FCB */
                    //Accept the first packet of session unconditionally and store the FCB value
                    /*
                    if(FCV){
                        FCB = Rx DLL FCB
                    }
                    */
                    if(Rx_DLL_HDR.c_field.detailed.fcv_dfc == 1){
                        wmbus_link_set_FCB(Rx_DLL_HDR.c_field.detailed.fcb_acd);
                    }
                    wmbus_link_flow_control();

                    platform_rf_stop_rx();   //javi

                    /* configure timer tTO(FAC Timeout) if Meter receives the data request from GW */
                    FAC_g_event = WMBUS_FAC_TIMER;
                    FAC_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tTO), wmbus_link_syncTimeoutProc, &FAC_g_event );
                    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "schedule FAC_TIMER (tTO=%d)\n", tTO);
//printf("FAC_ID=%d\n", FAC_scheduleId); //javi
#if 0
					/* Set RF Tx(timer) to send out */
                    //TODO: Calculate the expected time to configure the RF Tx
#else
                    //the previous tTxD scheduel event will trigger RF Tx
#endif
					WMBUS_config.sub_state = W4_RSP_ACK_TX;

                    /* prepare the responsing packet that will send out by tTxD schedule event */
                    // tTxD schedule event had sent in previous sub-state

                    //EN 13757-4: 2019 Table 35
                    //If the response function code is ACK or CNF-IR, it contains no application data
                    if((wmbus_link_get_func_code() == WMBUS_FUNCTION_ACK) || (wmbus_link_get_func_code() == WMBUS_FUNCTION_CNF_IR)){
                        wmbus_link_api_gen_packet(NULL, 0);
                    }
                    else{
                        //wmbus_link_api_gen_packet(staticData_1, staticData_1_size);    //replaced by ring buffer
                        if(wmbus_link_ring_buffer_read(wmbus_read_data, &wmbus_read_length)){
                            wmbus_link_api_gen_packet(wmbus_read_data, wmbus_read_length);
                        }
                        else{
                            WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "MTR has no data to send, so generate NULL packet\n");
                            wmbus_link_api_gen_packet(NULL, 0);
                        }
                    }

					WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Response of the first reqest to send out\n");
#if WMBUS_SUPPORT_SILABS
                    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "func_code=0x%x(0x%x) and CI field=0x%x\n", Tx_DLL_HDR.c_field.detailed.function_code, Tx_STL_HDR.access_number, wmbus_link_get_ci_field());
#else
                    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "func_code=0x%x, ACC(ELL:=0x%x, STL=0x%x) and CI field=0x%x\n", 
                    Tx_DLL_HDR.c_field.detailed.function_code, Tx_ELL_HDR.access_number, Tx_STL_HDR.access_number, wmbus_link_get_ci_field());
#endif

//printf("...TxID=%d...\n", Tx_scheduleId); //javi

					/*Based on mode type to use tTxD or tRM delay as timer*/
					if(0){	// Mode C
						//timer = current clk + tRM
					}
					else{
						//timer = lastTXclk + tTxD
					}

                    /* !!! Handle then notify the data, and decrypt if necessary here !!!*/
                    wmbus_link_api_notify_data2APP();

                    wmbus_link_dump_dbg_msg(&wmbus_dbg_msg_buffer);
                    wmbus_link_clear_dbg_msg(&wmbus_dbg_msg_buffer);

                    //Prepare the Tx packet but not send out immediately

				}
			}
			else if((trigger_event == WMBUS_RX_TIMEOUT) ||(trigger_event == WMBUS_RX_ERROR)){
				WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_ERROR, "Not receive request packet from GW to start session\n");
                /* Remove the Rx timer handled by FW if Rx fail */
                wise_schlr_remove(Rx_scheduleId);

				/* check the packt is ACK responsed for ACC_DMD */
				if(Tx_DLL_HDR.c_field.detailed.function_code != WMBUS_FUNCTION_ACC_DMD){	//!ACC_DMD
					//this case means SND-NR or ACC-NR then finishs the session.
					WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_ERROR, "SND-NR or ACC-NR not receive request packet from GW, so back to standby state\n");

                    /* remove the scheduleId of tTxD timer schedule event */
                    //Because Meter does not receive data request from GW, remove the schedule event for  responsing
                    //TODO: wise_schlr_remove(scheduleId);
                    wise_schlr_remove(Tx_scheduleId);

                    WMBUS_config.sub_state = SUBSTATE_MTR_STANDBY;

                    wmbus_link_dump_dbg_msg(&wmbus_dbg_msg_buffer);
                    wmbus_link_clear_dbg_msg(&wmbus_dbg_msg_buffer);
				}
				else{	
					/* check retry count */
					if(AccessDemandRetry < 6){
                        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Receive  ACK responding to ACC_DMD pkt fail, AccessDemandRetry=%d\n", AccessDemandRetry);

						AccessDemandRetry ++;
						
						WMBUS_config.sub_state = W4_FRT_PKT_TX;

                        /* resend the ACC_DMD */
                        /* the scheduleId of tTxD timer schedule event will resend*/

                        //TODO: mark this function that called by the callback function from tTxD timer schedule event
                        /* No retry ACC_DMD and increase access number every time */

                        /* If retry, use the last packet content directly */
                        //wmbus_link_api_gen_packet(staticData_1, staticData_1_size);    //javi
                        wmbus_link_api_gen_packet(wmbus_read_data, wmbus_read_length);
					}
					else{
                        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Had failed to receive ACC_DMD pkt %d times, back to standby state\n", AccessDemandRetry);

                        /* remove the scheduleId of tTxD timer schedule event */
                        //Because Meter does not receive data request from GW, remove the schedule event for responsing
                        //TODO: wise_schlr_remove(scheduleId);
                        wise_schlr_remove(Tx_scheduleId);

						WMBUS_config.sub_state = SUBSTATE_MTR_STANDBY;

						wmbus_link_dump_dbg_msg(&wmbus_dbg_msg_buffer);
						wmbus_link_clear_dbg_msg(&wmbus_dbg_msg_buffer);
					}
				}
			}
			break;
		case W4_RSP_ACK_TX:
			if(trigger_event == WMBUS_TX_DONE){
				WMBUS_config.sub_state = W4_NEXT_PKT_RX;
#if WMBUS_SUPPORT_SILABS
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Tx done, Tx the RSP or ACK  with func_code 0x%x(0x%x)to GW\n", Tx_DLL_HDR.c_field.detailed.function_code, Tx_STL_HDR.access_number);
#else
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Tx done, Tx the RSP or ACK  with func_code 0x%x, ACC(ELL:=0x%x, STL=0x%x) to GW\n",
                Tx_DLL_HDR.c_field.detailed.function_code, Tx_ELL_HDR.access_number, Tx_STL_HDR.access_number, wmbus_link_get_ci_field());
#endif

				WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "set Rx window and shedule next Tx\n");
                /* Set RF Rx(timer) to receive packet*/
                //TODO: timer = tRO min/max
                //1. tRO min to open Rx
                //scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tRO min), wmbus_link_syncRxProc, NULL );
                //the callback function to call platform_rf_start_rx();
                scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tRO_min), wmbus_link_syncRxProc, NULL );
//printf("PKT Rx On ID=%d\n", scheduleId);  //javi
                //2. tRO max for Rx timeout
                //g_event = WMBUS_RX_TIMEOUT
                //scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tRO max), wmbus_link_syncTimeoutProc, &g_event );

                Rx_g_event = WMBUS_RX_TIMEOUT;
                Rx_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tRO_max), wmbus_link_syncRxTimeoutProc, &Rx_g_event );
//printf("RxTOID=%d\n", Rx_scheduleId); //javi


                /* Set tTxD to send response or retry */
                //Tx_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tTxD), wmbus_link_syncTxProc, NULL );

                #if WMBUS_ADJUST_TIME
                Tx_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(timer_adjust_on_tick(wise_get_tu()*100)), wmbus_link_syncTxProc, NULL );
                #else
                Tx_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tTxD), wmbus_link_syncTxProc, NULL );
                #endif

//printf("TxID=%d\n", Tx_scheduleId); //javi
			}

            else if(trigger_event == WMBUS_FAC_TIMER){  //it should be tTO timer
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_ERROR, "FAC time out (tTO), so finish the session\n");

                /* remove the scheduleId of tTxD timer schedule event */
                //Because Meter does not receive data request from GW, remove the schedule event for responsing
                //TODO: wise_schlr_remove(scheduleId);
                wise_schlr_remove(Tx_scheduleId);

                wise_schlr_remove(Rx_scheduleId);
#if 0
                /* set timer to configure when to active */
                //count periodic timer (hours) to compose timer daily/monthly
#else
                /* the scheduleId of tDEC timer schedule event will trigger next session*/
#endif

#if RESTORE_FUNC_CODE
                wmbus_link_set_func_code(Meter_last_request_func_code);
                //printf("FAC M_last_req_code=%d\n", Meter_last_request_func_code); //javi
#endif

                //To avoid use unknown function code to start another session
                WMBUS_config.sub_state = SUBSTATE_MTR_STANDBY;

				wmbus_link_dump_dbg_msg(&wmbus_dbg_msg_buffer);
				wmbus_link_clear_dbg_msg(&wmbus_dbg_msg_buffer);
            }
            #if (defined WMBUS_DEMO) || (defined WMBUS_DEMO_MTR_REGISTER)
			else if(trigger_event == WMBUS_DEC_TIMER){
				WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_ERROR, "Root cause of DEC stop\n");	//javi
				DEC_g_event = WMBUS_DEC_TIMER;
				DEC_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tDEC), wmbus_link_syncTimeoutProc, &DEC_g_event );
				WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_ERROR, "Re-create DEC event DEC_ID=%d\n", DEC_scheduleId);
			}
			#endif

			break;
		case W4_NEXT_PKT_RX:
			if(trigger_event == WMBUS_RX_SYNC_WORD){
                /* remove the scheduleId of (tRO max) timer */
				wise_schlr_remove(Rx_scheduleId);
			}

			if(trigger_event == WMBUS_RX_DONE){
                //wmbus_link_api_parsing_packet();
				/* Parsing and valid Rx packet */
				if(wmbus_link_api_parsing_packet()){
                    /* handle it like as (trigger_event == WMBUS_RX_TIMEOUT) ||(trigger_event == WMBUS_RX_ERROR) */
                    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_ERROR, "Rx done at W4_NEXT_PKT_RX, so will re-send the last (ACK/RSP) packet,Tx_scheduleId= 0x%x\n", Tx_scheduleId);
                    /* Resend the same the last (ACK/RSP) packet */
                    //Therefore, do nothing here.
                    
                    WMBUS_config.sub_state = W4_RSP_ACK_TX;
                    
                    wmbus_link_dump_dbg_msg(&wmbus_dbg_msg_buffer);
                    wmbus_link_clear_dbg_msg(&wmbus_dbg_msg_buffer);
                    break;
				}

#if WMBUS_SUPPORT_SILABS
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Rx done, Rx request packet func_code 0x%x(0x%x) from GW in the session\n", Rx_DLL_HDR.c_field.detailed.function_code, Rx_STL_HDR.access_number);
#else
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Rx done, Rx request packet func_code 0x%x, ACC(ELL:=0x%x, LTL=0x%x) from GW in the session\n",
                Rx_DLL_HDR.c_field.detailed.function_code, Rx_ELL_HDR.access_number, Rx_LTL_HDR.access_number);
#endif

				/* check is SND-NKE or not */
				if(Rx_DLL_HDR.c_field.detailed.function_code == WMBUS_FUNCTION_SND_NKE){
					WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Received NKE so finish this session\n");
                    /* remove the scheduleId of tTO(FAC Timeout) timer schedule event */
                    //Because Meter does not receive data request from GW, remove the schedule event for responsing
                    //TODO: wise_schlr_remove(scheduleId);
                    wise_schlr_remove(FAC_scheduleId);

                    /* remove the scheduleId of tTxD timer schedule event */
                    //Because Meter does not receive data request from GW, remove the schedule event for responsing
                    //TODO: wise_schlr_remove(scheduleId);
                    wise_schlr_remove(Tx_scheduleId);
#if 0
					/* set timer to configure when to active */
					//count periodic timer (hours) to compose timer daily/monthly
					//TODO: 
#else
                    /* the scheduleId of tDEC timer schedule event will trigger next session*/
#endif

#if RESTORE_FUNC_CODE
                    //To avoid use unknown function code to start another session
                    wmbus_link_set_func_code(Meter_last_request_func_code);
//                    WMBUS_DBG_MSG_PRINTF("w4_M_last_req_code=%d\n", Meter_last_request_func_code); //javi
#endif

                    /* !!! Handle then notify the data, and decrypt if necessary here !!!*/
                    wmbus_link_api_notify_data2APP();

					WMBUS_config.sub_state = SUBSTATE_MTR_STANDBY;
				}
                else{
                    /* Receive the packet from GW, remove the last sent out data */
                    //wmbus_link_ring_buffer_remove(&rb);
                    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Receive the NEXT packets from GW\n");  //javi
					WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_DEBUG, "ring buffer: rb_p->tail=%d, wmbus_read_last_index=%d\n", rb_p->tail, wmbus_read_last_index);
                    if(rb_p->tail == wmbus_read_last_index){
                        wmbus_link_ring_buffer_remove();
                        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Delete the last sent out data\n");  //javi
                    }

				    /* FCV/FCB */
                    //Accept the first packet of session unconditionally and store the FCB value
                    /*
                    if(FCV){
                        if(FCB != Rx DLL FCB){
                            accept
                            //update FCB
                            FCB = Rx DLL FCB
                        }
                        else{
                            ignore
                        }
                    }
                    */
                    if(Rx_DLL_HDR.c_field.detailed.fcv_dfc == 1){
                        if(Rx_DLL_HDR.c_field.detailed.fcb_acd != wmbus_link_get_FCB()){
                            //update FCB
                            wmbus_link_set_FCB(Rx_DLL_HDR.c_field.detailed.fcb_acd);
                            WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "MTR updated FCB=%d\n", Rx_DLL_HDR.c_field.detailed.fcb_acd);
                        }
                        else{
                            WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "MTR received packet FCB=%d, it is invalid and feedback NACK.\n", Rx_DLL_HDR.c_field.detailed.fcb_acd);
                            wmbus_link_set_func_code(WMBUS_FUNCTION_NACK);
                        }
                    }

//check ACD here
					/* Generate the response packet to feedback */
                    wmbus_link_flow_control();

					WMBUS_config.sub_state = W4_RSP_ACK_TX;


					/* Set tTO timer*/
//                    printf("reset  tTO\n"); //javi
                    /* remove the scheduleId of tTO(FAC Timeout) timer schedule event */
                    //wise_schlr_remove(scheduleId);
                    wise_schlr_remove(FAC_scheduleId);

                    /* configure timer tTO(FAC Timeout) to send out response if Meter receives the data request from GW */
                    //g_event = WMBUS_FAC_TIMER
                    //scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tTO), syncTimeoutProc, &test_num );
                    FAC_g_event = WMBUS_FAC_TIMER;
                    FAC_scheduleId = wise_schlr_add_single(US_TO_SCHLR_UNIT(tTO), wmbus_link_syncTimeoutProc, &FAC_g_event );

                    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "MTR received packet then reset tTO=%d. FAC_scheduleId=%d\n", tTO, FAC_scheduleId);

#if 0
                    /* Set RF Tx(timer) to send out */
                    //TODO: Calculate the expected time to configure the RF Tx
#else
                    //the previous tTxD scheduel event will trigger RF Tx
#endif

//TODO: Data should be added by user in advance, so this should be removed later.
//wmbus_link_ring_buffer_write(&rb, staticData_2, staticData_2_size);  //javi


//                    printf("Configure fun_code=0x%x and CI field=0x%x\n", wmbus_link_get_func_code(), wmbus_link_get_ci_field());  //javi
                    //EN 13757-4: 2019 Table 35
                    //If the response function code is ACK, NACK or CNF-IR, it contains no application data
                    if((wmbus_link_get_func_code() == WMBUS_FUNCTION_ACK) ||(wmbus_link_get_func_code() == WMBUS_FUNCTION_NACK) || (wmbus_link_get_func_code() == WMBUS_FUNCTION_CNF_IR)){
                        wmbus_link_api_gen_packet(NULL, 0);
                    }
                    else{
                        //wmbus_link_api_gen_packet(staticData_1, staticData_1_size);    //replaced by ring buffer
                        if(wmbus_link_ring_buffer_read(wmbus_read_data, &wmbus_read_length)){
                            wmbus_link_api_gen_packet(wmbus_read_data, wmbus_read_length);
                        }
                        else{
                            wmbus_link_api_gen_packet(NULL, 0);
                        }
                    }

//printf("~TxID=%d~\n", Tx_scheduleId); //javi

                    /* Here we can printf and don't wrong timing issue */
                    //Tx_DLL_HDR => the last sent out packet
                    //Rx_DLL_HDR => the last received packet

                    
                    /* !!! Handle then notify the data, and decrypt if necessary here !!!*/
                    wmbus_link_api_notify_data2APP();
 
					/*Based on mode type to use tTxD or tRM delay as timer*/
					if(0){	// Mode C
						//timer = current clk + tRM
					}
					else{
						//timer = lastTXclk + tTxD
					}
				}

				wmbus_link_dump_dbg_msg(&wmbus_dbg_msg_buffer);
				wmbus_link_clear_dbg_msg(&wmbus_dbg_msg_buffer);
			}
			else if((trigger_event == WMBUS_RX_TIMEOUT) ||(trigger_event == WMBUS_RX_ERROR)){
				WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_ERROR, "Not received request packet(trigger_event=0x%x), so will re-send the last (ACK/RSP) packet,Tx_scheduleId= 0x%x\n", trigger_event, Tx_scheduleId);
                /* Remove the Rx timer handled by FW if Rx fail */
                wise_schlr_remove(Rx_scheduleId);

				WMBUS_config.sub_state = W4_RSP_ACK_TX;

                wmbus_link_dump_dbg_msg(&wmbus_dbg_msg_buffer);
                wmbus_link_clear_dbg_msg(&wmbus_dbg_msg_buffer);

                /* the scheduleId of tTxD timer schedule event will trigger RF Tx to resend*/
			}
			else if(trigger_event == WMBUS_FAC_TIMER){	//it should be tTO timer
				WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "FAC time out (tTO), so finish the session\n");

                /* remove the scheduleId of tTxD timer schedule event */
                //Because Meter does not receive data request from GW, remove the schedule event for responsing
                //TODO: wise_schlr_remove(scheduleId);
                wise_schlr_remove(Tx_scheduleId);

                wise_schlr_remove(Rx_scheduleId);
#if 0
				/* set timer to configure when to active */
				//count periodic timer (hours) to compose timer daily/monthly
#else
                /* the scheduleId of tDEC timer schedule event will trigger next session*/
#endif

#if RESTORE_FUNC_CODE
                wmbus_link_set_func_code(Meter_last_request_func_code);
                //printf("FAC M_last_req_code=%d\n", Meter_last_request_func_code); //javi
#endif

                //To avoid use unknown function code to start another session
				WMBUS_config.sub_state = SUBSTATE_MTR_STANDBY;

				wmbus_link_dump_dbg_msg(&wmbus_dbg_msg_buffer);
				wmbus_link_clear_dbg_msg(&wmbus_dbg_msg_buffer);
			}
			break;

		default:
			break;
	}
}


