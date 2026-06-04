#include <stdio.h>
#include <stdlib.h>
#include "wmbus_datalink_generic.h"
#include "wmbus_datalink_fsm.h"
#include "wmbus_datalink_dll.h"

t_WMBUS_Config WMBUS_config;

void wmbus_link_fsm_init(void){
	/* read the parameters, role and state  in flash in the future. */
	//printf("gRole(0/1: GW/Meter):%d\n", wmbus_link_get_role());
	if( wmbus_link_get_role() == WMBUS_METER){
		/* check installed or not */
		//1. read the flag stored in flash 
		//2. press button to toogle GPIO => !gSendInstallationRequest
		//gSendInstallationRequest = get_meter_install_flag();
		
		if(wmbus_link_get_is_installed()){
			WMBUS_config.state = STATE_STANDBY;
			WMBUS_config.sub_state = SUBSTATE_MTR_STANDBY;
		}
		else{
            /* Set Timer(1 ms) to trigger event for installing Meter */
            
            WMBUS_config.state = STATE_UNINSTALLED;
            WMBUS_config.sub_state = SUBSTATE_MTR_IDLE;
		}
	}
	else{    // GW role
		WMBUS_config.state = STATE_STANDBY;
		WMBUS_config.sub_state = SUBSTATE_GW_STANDBY;
	}

	/* configure the related parameters of mode */

}

void wmbus_link_fsm(uint8_t trigger_event){
	//printf("state=%d sub_state = %d, trigger_event=%d\n", WMBUS_config.state, WMBUS_config.sub_state, trigger_event);   //javi
	switch(WMBUS_config.state){
		case STATE_UNINSTALLED:
			meter_handle_install_fsm(trigger_event);
			break;

		case STATE_STANDBY:
			if(wmbus_link_get_role() == WMBUS_METER){
				meter_handle_fsm(trigger_event);
			}
			else{
				gw_handle_fsm(trigger_event);
			}
			break;

		default:
			break;
	}
} 

void wmbus_link_fsm_translate(uint8_t module, uint32_t event){
    wmbus_link_fsm((uint8_t)event);
}

