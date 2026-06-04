/*
 * Copyright (C) 2025 Elite Semiconductor Microelectronics Technology Inc
 * All rights reserved.
 *
 */

#include "es_platform_components.h"
#if SHELL_WMBUS
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>
#include <unistd.h>
#include "wmbus_datalink_cmd.h"
#include "wmbus_datalink_api.h"
#include "wmbus_datalink_fsm.h"
#include "wmbus_datalink_ring_buffer.h"

#ifdef WMBUS_DTM
#include "wmbus_datalink_dtm.h"
#endif
//system level command line
extern int _helpCmd(int argc, char **argv);
static int _rebootCmd(int argc, char **argv);
static int _read32Cmd(int argc, char **argv);
static int _write32Cmd(int argc, char **argv);


struct shellCommand appShellCmds[] = {
    {"help", "help", _helpCmd},
    {"reset", "reboot system", _rebootCmd},
    {"r32", "dump addr(HEX)", _read32Cmd},
    {"w32", "dump addr(HEX)", _write32Cmd},

    
#if SHELL_WMBUS
    {"wm", "<wmbus help>", WMbusCommandHandler},
#endif
};

int32_t wmbus_link_shlcmds_init()
{
    shlcmd_set_ext_cmd_table(appShellCmds, sizeof(appShellCmds) /
                                               sizeof(struct shellCommand));

    return WISE_SUCCESS;
}

static int _rebootCmd(int argc, char **argv)
{
    wise_sys_chip_reset();

    return SHLCMD_DONE;
}


//Wireless M-Bus command line
static int _dbgCmd(int argc, char **argv);
static int _roleCmd(int argc, char **argv);
static int _modeCmd(int argc, char **argv);
static int _funccodeCmd(int argc, char **argv);
static int _fsmCmd(int argc, char **argv);
static int _installedCmd(int argc, char **argv);
static int _secCmd(int argc, char **argv);
static int _keyCmd(int argc, char **argv);
static int _txCmd(int argc, char **argv);
static int _txlastCmd(int argc, char **argv);
static int _rxCmd(int argc, char **argv);
static int _connTableCmd(int argc, char **argv);
static int _setinfoCmd(int argc, char **argv);
static int _admCmd(int argc, char **argv);
static int _gwonlyCmd(int argc, char **argv);
static int _connCmd(int argc, char **argv);
static int _txq2rbCmd(int argc, char **argv);
static int _writeDataCmd(int argc, char **argv);
static int _dumpDataCmd(int argc, char **argv);
static int _removeDataCmd(int argc, char **argv);
static int _dumpConnTableCmd(int argc, char **argv);
static int _removeConnTableCmd(int argc, char **argv);
static int _dumpDBGmsgCmd(int argc, char **argv);
static int _startCmd(int argc, char **argv);
static int _stopCmd(int argc, char **argv);
static int _timingCmd(int argc, char **argv);
static int _testCmd(int argc, char **argv);
#ifdef WMBUS_DTM
static int _dtmCmd(int argc, char **argv);
#endif

static const struct shellCommand m_CmdList[] = {
    {"help", "wmbus function", _helpCmd},
    {"dbg", "wmbus dbg level", _dbgCmd},
    {"role", "wmbus role", _roleCmd},
    {"mode", "wmbus mode", _modeCmd},
    {"func", "wmbus func code", _funccodeCmd},
    {"fsm", "wmbus trigger fsm event", _fsmCmd},
    {"installed", "wmbus Meter installed", _installedCmd},
    {"sec", "wmbus security mode", _secCmd},
    {"key", "wmbus encrypt key", _keyCmd},
    {"tx", "wmbus send out packet [prim] [fcb] [fcv] [func_code] or  [func_code]", _txCmd},
    {"txlast", "wmbus send out the last packet", _txlastCmd},
    {"rx", "wmbus rx [on/off]", _rxCmd},
    {"connTable", "wmbus connection table max setting", _connTableCmd},
    {"setinfo", "wmbus set the basic information", _setinfoCmd},
    {"adm", "wmbus enable admission ctrl", _admCmd},
    {"gwonly", "wmbus meter only accept gw", _gwonlyCmd},
    {"conn", "wmbus conn add/del/clr", _connCmd},
    {"txq", "wmbus change to the Tx queue of connection table", _txq2rbCmd},
    {"wr", "wmbus write data", _writeDataCmd},
    {"dump", "wmbus read data", _dumpDataCmd},
    {"rm", "wmbus remove data", _removeDataCmd},
    {"ct", "wmbus dump connection table", _dumpConnTableCmd},
    {"rmct", "wmbus remove connection table", _removeConnTableCmd},
    {"dm", "wmbus dump debug message", _dumpDBGmsgCmd},
    {"start", "wmbus start FSM", _startCmd},
    {"stop", "wmbus stop Meter demo loop", _stopCmd},
    {"timing", "wmbus check Rx2Tx timing ", _timingCmd},
    {"test", "test", _testCmd},
#ifdef WMBUS_DTM
    {"dtm", "wmbus Direct Test Mode", _dtmCmd},
#endif
};

int WMbusCommandHandler(int argc, char **argv)
{
    return commonCommandHandler(
        argc, argv, m_CmdList, sizeof(m_CmdList) / sizeof(struct shellCommand));
}

static int _read32Cmd(int argc, char **argv)
{
    uint32_t reg;
    uint32_t value;

    if (argc == 2) {
        reg   = strtoul(argv[1], NULL, 16);
        value = *(volatile uint32_t *)(reg);
        printf("r %08lx=> %08lx\n", reg, value);
        return SHLCMD_HIST | SHLCMD_DONE;
    } else {
        printf("input error!\n");
        printf("r32 addr_hex\n");
    }
    return SHLCMD_DONE;
}

static int _write32Cmd(int argc, char **argv)
{
    uint32_t reg;
    uint32_t value;

    if (argc == 3) {
        reg                         = strtoul(argv[1], NULL, 16);
        value                       = strtoul(argv[2], NULL, 16);
        *(volatile uint32_t *)(reg) = value;
        printf("w %08lx %08lx=> %08lx\n", reg, value, *(volatile uint32_t *)(reg));
        return SHLCMD_HIST | SHLCMD_DONE;
    } else {
        printf("input error!\n");
        printf("w32 addr_hex value_hex\n");
    }
    return SHLCMD_DONE;
}

static int _dbgCmd(int argc, char **argv)
{
    if (argc != 3) {
        //printf("wmbus dbg [level], current level: %d\n", wmbus_link_get_dbg_msg_level());
        return SHLCMD_HIST | SHLCMD_DONE;
    }

    uint8_t level = strtoul(argv[2], NULL, 0);
    //Unexplained parameter g_wmbus_dbg_msg_level=0 causes system crash.
    if ((level > 0) && (level < 4)) {
        wmbus_link_clear_debug_message();
        wmbus_link_set_dbg_msg_level(level);
        printf("wmbus set level: %d\n", level);
    } else {
        printf("The value of level is invalid, and current level is %d\n", wmbus_link_get_dbg_msg_level());
        return SHLCMD_HIST | SHLCMD_DONE;
    }

    return SHLCMD_HIST | SHLCMD_DONE;
}

static int _roleCmd(int argc, char **argv)
{
    if (argc != 3) {
        printf("wmbus role [role], current role: %d\n", wmbus_link_get_role());
        return SHLCMD_HIST | SHLCMD_DONE;
    }

    uint8_t role = strtoul(argv[2], NULL, 0);
    if ((role == 0) || (role == 1)) {
        wmbus_link_set_role(role);
        printf("wmbus set role: %s\n", wmbus_link_get_role() ? "Meter" : "GW");
    } else {
        printf("The value of role should be 0 or 1\n");
        return SHLCMD_HIST | SHLCMD_DONE;
    }

    return SHLCMD_HIST | SHLCMD_DONE;
}

//This command line just for RD and test case purpose
static int _modeCmd(int argc, char **argv)
{
    if (argc != 3) {
        printf("wmbus mode [mode], current mode: %d\n", wmbus_link_get_mode());
        return SHLCMD_HIST | SHLCMD_DONE;
    }

    uint8_t mode = strtoul(argv[2], NULL, 0);
    if (mode >= 0) {
        wmbus_link_set_mode(mode);
    } else {
        printf("The value of mode should not be less than 0\n");
        return SHLCMD_HIST | SHLCMD_DONE;
    }

    return SHLCMD_HIST | SHLCMD_DONE;
}

static int _funccodeCmd(int argc, char **argv)
{
    if (argc != 3) {
        printf("wmbus func [func code]\n");
        return SHLCMD_HIST | SHLCMD_DONE;
    }

    //string to Hex base
    uint8_t func_code = strtoul(argv[2], NULL, 16);
    if (func_code >= 0) {
        wmbus_link_set_func_code(func_code);
    } else {
        printf("The value of func_code should not be less than 0\n");
        return SHLCMD_HIST | SHLCMD_DONE;
    }

    return SHLCMD_HIST | SHLCMD_DONE;
}

static int _fsmCmd(int argc, char **argv)
{
    if (argc != 3) {
        printf("wmbus fsm [fsm_event]\n");
        wmbus_link_show_state();
        return SHLCMD_HIST | SHLCMD_DONE;
    }

    uint8_t fsm_event = strtoul(argv[2], NULL, 0);
    if (fsm_event >= 0) {
        wmbus_link_trigger_fsm_event(fsm_event);
    } else {
        printf("The value of fsm_event should not be less than 0\n");
        return SHLCMD_HIST | SHLCMD_DONE;
    }

    return SHLCMD_HIST | SHLCMD_DONE;
}

static int _installedCmd(int argc, char **argv)
{
    if (argc != 3) {
        printf("wmbus install [set Meter install]\n");
        printf("Meter is %s\n",
               wmbus_link_get_is_installed() ? "installed" : "uninstalled");
        return SHLCMD_HIST | SHLCMD_DONE;
    }

    uint8_t is_installed = strtoul(argv[2], NULL, 0);
    if (is_installed >= 0) {
        wmbus_link_set_is_installed(is_installed);
    } else {
        printf("The value of is_installed should not be less than 0\n");
        return SHLCMD_HIST | SHLCMD_DONE;
    }

    return SHLCMD_HIST | SHLCMD_DONE;
}

static int _secCmd(int argc, char **argv)
{
    if (argc != 3) {
        printf("wmbus sec [security mode], current security mode: %d\n", wmbus_link_get_security_mode());
        return SHLCMD_HIST | SHLCMD_DONE;
    }

    uint8_t _data = strtoul(argv[2], NULL, 0);
    if (_data >= 0) {
        wmbus_link_set_security_mode(_data);
    } else {
        printf("The value of encryption should not be less than 0\n");
        return SHLCMD_HIST | SHLCMD_DONE;
    }

    return SHLCMD_HIST | SHLCMD_DONE;
}

static int _keyCmd(int argc, char **argv)
{
    if (argc != 18) {
        printf("wmbus key (%d/16) bytes\n", argc-2);
        return SHLCMD_HIST | SHLCMD_DONE;
    }

    uint8_t key[16] = {0};

    for (int i = 0; i < 16; i++) {
        key[i] = strtoul(argv[2 + i], NULL,16);
    }

    wmbus_link_set_encrypt_key(key);

    return SHLCMD_HIST | SHLCMD_DONE;
}

static int _txCmd(int argc, char **argv)
{
#if 0
    if (argc == 3) {
        printf("wmbus tx [func_code]\n");

        //string to Hex base
        uint8_t func_code = strtoul(argv[2], NULL, 16);
        if (func_code >= 0) {
            wmbus_link_set_func_code(func_code);
        } else {
            printf("The value of func_code should not be less than 0\n");
            return SHLCMD_HIST | SHLCMD_DONE;
        }
    }
    else {
        if (argc != 6) {
            printf("wmbus tx [prim] [fcb] [fcv] [func_code]\n");
            return SHLCMD_HIST | SHLCMD_DONE;
        }

        uint8_t prim = strtoul(argv[2], NULL, 0);
        if (prim >= 0) {
            wmbus_link_set_primary(prim);
        } else {
            printf("The value of primary should not be less than 0\n");
            return SHLCMD_HIST | SHLCMD_DONE;
        }

        uint8_t fcb = strtoul(argv[3], NULL, 0);
        if (fcb >= 0) {
            wmbus_link_set_FCB(fcb);
        } else {
            printf("The value of fcb should not be less than 0\n");
            return SHLCMD_HIST | SHLCMD_DONE;
        }

        uint8_t fcv = strtoul(argv[4], NULL, 0);
        if (fcv >= 0) {
            wmbus_link_set_FCV(fcv);
        } else {
            printf("The value of fcv should not be less than 0\n");
            return SHLCMD_HIST | SHLCMD_DONE;
        }

        //string to Hex base
        uint8_t func_code = strtoul(argv[5], NULL, 16);
        if (func_code >= 0) {
            wmbus_link_set_func_code(func_code);
        } else {
            printf("The value of func_code should not be less than 0\n");
            return SHLCMD_HIST | SHLCMD_DONE;
        }

        printf("[prim] [fcb] [fcv] [func_code]: %d, %d, %d, %d\n", prim, fcb,
               fcv, func_code);
    }

	printf("Use the default data as payload\n");
	wmbus_link_api_gen_packet(staticData_1, staticData_1_size);
    wmbus_link_tx_packet_directly();
#else
    uint8_t test_case = strtoul(argv[2], NULL, 0);
    wmbus_link_tx_test_packet(test_case);
#endif
    return SHLCMD_HIST | SHLCMD_DONE;
}

static int _txlastCmd(int argc, char **argv)
{
    wmbus_link_tx_packet_directly();

    return SHLCMD_HIST | SHLCMD_DONE;
}

static int _rxCmd(int argc, char **argv)
{
	if (0 == strcmp(argv[2], "on")) 
	{
		debug_print("wmbus rx on\n");
		platform_rf_start_rx();
	} 
	else if (0 == strcmp(argv[2], "off")) 
	{
		debug_print("wmbus rx off\n");
		platform_rf_stop_rx();
	} 
}

uint32_t stack_limit = 12200;
uint32_t unitary_connection_size = 328;
static int _connTableCmd(int argc, char **argv)
{
    if (argc != 4) {
        printf("wmbus connTable [max_conn] [max_tx_queue]\n");
        wmbus_link_show_conn_max();
        return SHLCMD_HIST | SHLCMD_DONE;
    }

	uint16_t max_conn = strtoul(argv[2], NULL, 10);
	uint16_t max_tx_queue = strtoul(argv[3], NULL, 10);

	if( (max_conn == 0) || (max_tx_queue == 0)){
		printf("Please check either max_conn=%d or max_tx_queue=%d not to be zero\n", max_conn, max_tx_queue);
	    return SHLCMD_HIST | SHLCMD_DONE;
	}

	if(unitary_connection_size * max_conn * (max_tx_queue+1) > stack_limit){
		printf("The connection table size will be larger than stack_limit=%d bytes\n", stack_limit);
		printf("Please reduce max_conn=%d, max_tx_queue=%d and re-configure\n", max_conn, max_tx_queue);
		return SHLCMD_HIST | SHLCMD_DONE;
	}
	else{
		printf("Configure max_conn=%d, max_tx_queue=%d\n", max_conn, max_tx_queue);
	}

	wmbus_link_free_connection_table();
	wmbus_link_set_conn_max(max_conn, max_tx_queue);

    return SHLCMD_HIST | SHLCMD_DONE;
}

static int _setinfoCmd(int argc, char **argv)
{
    if (argc != 6) {
        printf("wmbus setinfo [id] [manufacturer] [version] [device_type]\n");
        wmbus_link_show_device_info();
        return SHLCMD_HIST | SHLCMD_DONE;
    }

    WMBUS_LINK_device_info_t dev_info = {0};

    dev_info.id = strtoul(argv[2], NULL, 16);
    
    for (int i = 0; i < 3; i++) {
        dev_info.manufacturer[i] = argv[3][i];
    }

    dev_info.version = strtoul(argv[4], NULL, 10);
    dev_info.devType = strtoul(argv[5], NULL, 10);

	printf("id=0x%x, manufacturer=%c%c%c, version=0x%x, device_type=0x%x\n", dev_info.id, dev_info.manufacturer[0],  dev_info.manufacturer[1], dev_info.manufacturer[2], dev_info.version, dev_info.devType);

	wmbus_link_set_device_info(&dev_info);

    return SHLCMD_HIST | SHLCMD_DONE;
}


static int _admCmd(int argc, char **argv)
{
    if (argc != 3) {
        printf("wmbus adm [0/1] and current value is %d\n", wmbus_link_gw_is_admission_ctrl_enabled());
        return SHLCMD_HIST | SHLCMD_DONE;
    }

	uint8_t valid_en = strtoul(argv[2], NULL, 0);

	if(valid_en != 0){
		valid_en = 1;
	}

	debug_print("wmbus enable admission ctrl: %s\n", (valid_en == 1)? "on": "off");
	wmbus_link_gw_set_admission_ctrl_enabled(valid_en);

	return SHLCMD_HIST | SHLCMD_DONE;
}

static int _gwonlyCmd(int argc, char **argv)
{
    if (argc < 3) {
        printf("wmbus gwonly [switch] [gw_id] and current status: %s, gw_id:0x%x\n", (wmbus_link_get_meter_only_accept_gw() == 1)? "on": "off", wmbus_link_get_verify_gw_id());
        return SHLCMD_HIST | SHLCMD_DONE;
    }

	uint8_t valid_en = strtoul(argv[2], NULL, 0);

	if(valid_en != 0){
		valid_en = 1;
	}

    if(argc == 4){
        uint32_t gw_id = strtoul(argv[3], NULL, 16);
        wmbus_link_set_verify_gw_id(gw_id);
    }

	debug_print("wmbus meter only accept gw: %s, gw_id:0x%x\n", (valid_en == 1)? "on": "off", wmbus_link_get_verify_gw_id());
	wmbus_link_set_meter_only_accept_gw(valid_en);

	return SHLCMD_HIST | SHLCMD_DONE;
}

static int _connCmd(int argc, char **argv)
{
    //printf("argc = %d\n", argc);

    if (argc < 3) {
        printf("wmbus conn [add/del/clr]\n");
        wmbus_link_print_connections();
        return SHLCMD_HIST | SHLCMD_DONE;
    }

	if (0 == strcmp(argv[2], "add")) {
        if (argc != 7) {
            printf("wmbus conn add [id] [manufacturer] [version] [device_type]\n");
            return SHLCMD_HIST | SHLCMD_DONE;
        }
        
        WMBUS_LINK_device_info_t dev_info = {0};
        
        dev_info.id = strtoul(argv[3], NULL, 16);
        
        for (int i = 0; i < 3; i++) {
            dev_info.manufacturer[i] = argv[4][i];
        }
        
        dev_info.version = strtoul(argv[5], NULL, 10);
        dev_info.devType = strtoul(argv[6], NULL, 10);
        
        printf("id=0x%x, manufacturer=%c%c%c, version=0x%x, device_type=0x%x\n", dev_info.id,
        dev_info.manufacturer[0], dev_info.manufacturer[1], dev_info.manufacturer[2], dev_info.version, dev_info.devType);
        
        wmbus_link_gw_connection_add_device(&dev_info);

	} 
	else if (0 == strcmp(argv[2], "del")) {
	    if (argc != 4) {
            printf("wmbus conn del [id]\n");
            return SHLCMD_HIST | SHLCMD_DONE;
        }
        
        uint32_t id = strtoul(argv[3], NULL, 16);
        if(wmbus_link_remove_connection(id)){
            printf("id=0x%x had been removed from connection table\n", id);
        }
        else{
            printf("can not find id=0x%x  to remove\n", id);
        }
	} 
	else if (0 == strcmp(argv[2], "clr")) {
        wmbus_link_clear_connection_table();
    	printf("clear connection table\n");
	}

    return SHLCMD_HIST | SHLCMD_DONE;
}

static int _txq2rbCmd(int argc, char **argv)
{
    if (argc != 3) {
        printf("wmbus txq [device_ID]\n");
        return SHLCMD_HIST | SHLCMD_DONE;
    }

    //string to Hex base
    uint32_t device_id = strtoul(argv[2], NULL, 16);
    if (device_id >= 0) {
	    printf("device_id=0x%x\n", device_id);
        if(wmbus_link_find_connection_by_id(device_id) == NULL){
			printf("The connection id = 0x%x is not existed in the connection table\n", device_id);
        }
        else{
			wmbus_link_find_tx_queue_by_id(device_id);
        }
    } else {
        printf("The value of device_id should not be less than 0\n");
    }

    return SHLCMD_HIST | SHLCMD_DONE;
}

static int _writeDataCmd(int argc, char **argv)
{
    if (argc < 5) {
        printf("wmbus wr [device_ID] [length] [hex bytes...]\n");
        return SHLCMD_HIST | SHLCMD_DONE;
    }

    uint32_t device_id = strtoul(argv[2], NULL, 16);

    uint16_t length = strtoul(argv[3], NULL, 0);
    if (length == 0 || length > EACH_SIZE) {
        printf("Invalid length: %u\n", length);
        return SHLCMD_HIST | SHLCMD_DONE;
    }

    if ((uint16_t)(argc - 4) != length) {
        printf("There are %u bytes data not equal to expected %u bytes.\n", (argc - 4), length);
        return SHLCMD_HIST | SHLCMD_DONE;
    }

    uint8_t store_data[EACH_SIZE] = {0};
    //printf("length=%d, data: ", length);    //javi
    for (uint16_t i = 0; i < length; i++) {
        store_data[i] = (uint8_t)strtoul(argv[4 + i], NULL, 16);  // hex format
        //printf("0x%02x ", store_data[i]);   //javi
    }
    //printf("\n");   //javi
    if(wmbus_link_get_role() == WMBUS_GW){
        wmbus_link_GW_pre_encryption(device_id, store_data, length);
    }
    else{
        if( !wmbus_link_ring_buffer_write(store_data, length)){
            printf("RB write fail\n");
        }
    }
    return SHLCMD_HIST | SHLCMD_DONE;
}

static int _dumpDataCmd(int argc, char **argv)
{
    wmbus_link_dump_ring_buffer_data();

    return SHLCMD_HIST | SHLCMD_DONE;
}

static int _removeDataCmd(int argc, char **argv)
{
    wmbus_link_ring_buffer_remove();

    return SHLCMD_HIST | SHLCMD_DONE;
}

static int _dumpConnTableCmd(int argc, char **argv)
{
    wmbus_link_dump_connection_table();

    return SHLCMD_HIST | SHLCMD_DONE;
}

static int _removeConnTableCmd(int argc, char **argv)
{
    if (argc != 3) {
        printf("wmbus rmct [device_ID]\n");
        return SHLCMD_HIST | SHLCMD_DONE;
    }

    //string to Hex base
    uint32_t device_id = strtoul(argv[2], NULL, 16);
    if (device_id >= 0) {
	    printf("device_id=0x%x\n", device_id);
        wmbus_link_remove_connection(device_id);
    } else {
        printf("The value of device_id should not be less than 0\n");
        return SHLCMD_HIST | SHLCMD_DONE;
    }

    return SHLCMD_HIST | SHLCMD_DONE;
}

static int _dumpDBGmsgCmd(int argc, char **argv)
{
    wmbus_link_dump_debug_message();
    wmbus_link_clear_debug_message();

    return SHLCMD_HIST | SHLCMD_DONE;
}

static int _startCmd(int argc, char **argv)
{
    //Load the latest parameters
    //wmbus_link_default_parameters();

    //Init RF
    //platform_rf_deinit();
    //platform_wmbus_rf_init();

    //Trigger system start
    wmbus_link_start();

    return SHLCMD_HIST | SHLCMD_DONE;
}

static int _stopCmd(int argc, char **argv)
{
    wmbus_link_stop();

    return SHLCMD_HIST | SHLCMD_DONE;
}

static int _timingCmd(int argc, char **argv)
{
    wmbus_link_dump_timing_check();

    return SHLCMD_HIST | SHLCMD_DONE;
}

uint8_t store_data_3[3] = {1, 2, 3};
uint8_t store_data_4[4] = {1, 2, 3, 4};
uint8_t store_data_5[5] = {1, 2, 3, 4, 5};
uint8_t store_data_6[6] = {1, 2, 3, 4, 5, 6};

static int _testCmd(int argc, char **argv)
{
    uint8_t test_case = strtoul(argv[2], NULL, 0);
    if(test_case == 1){
        wmbus_link_GW_pre_encryption(0x80000001, store_data_3, 3);
        wmbus_link_GW_pre_encryption(0x80000001, store_data_4, 4);
        wmbus_link_dump_ring_buffer_data();

        store_data_3[0] ++;
        store_data_4[0] ++;
    }
    else if(test_case == 2){
        wmbus_link_GW_pre_encryption(0x40000001, store_data_5, 5);
        wmbus_link_GW_pre_encryption(0x40000001, store_data_6, 6);
        wmbus_link_dump_ring_buffer_data();

        store_data_5[0] ++;
        store_data_6[0] ++;
    }
    else if(test_case == 9){
        wmbus_link_GW_pre_encryption(0x80000001, store_data_3, 3);
        wmbus_link_GW_pre_encryption(0x80000001, store_data_4, 4);
        wmbus_link_dump_ring_buffer_data();

        wmbus_link_GW_pre_encryption(0x40000001, store_data_5, 5);
        wmbus_link_GW_pre_encryption(0x40000001, store_data_6, 6);
        wmbus_link_dump_ring_buffer_data();

        store_data_3[0] ++;
        store_data_4[0] ++;
        store_data_5[0] ++;
        store_data_6[0] ++;
    }    

    wmbus_link_dump_debug_message();
    wmbus_link_clear_debug_message();
    return SHLCMD_HIST | SHLCMD_DONE;
}

#ifdef WMBUS_DTM
static int _dtmCmd(int argc, char **argv)
{
    if (argc <= 3) {
        goto invalid;
    }

	if (strcmp(argv[2], "init") == 0){
		if (argc < 5){
			goto invalid;
		}
		uint8_t mode= strtoul(argv[3], NULL, 10);
		uint8_t role= strtoul(argv[4], NULL, 10);
		wmbus_link_DTM_init(role, mode);
	}
	else if (strcmp(argv[2], "tx") == 0){
		uint8_t data_len = strtoul(argv[3], NULL, 10);
		uint8_t data_type = strtoul(argv[4], NULL, 10);
        uint32_t count = strtoul(argv[5], NULL, 10);
		uint32_t interval = strtoul(argv[6], NULL, 10);

		if (argc < 7){
			goto invalid;
		}

        if (data_len > 0) {
            printf("The data_len is %d bytes\n", data_len);
        } else {
			data_len = 1;
            printf("Set data_len as %d bytes\n", data_len);
        }

        if (data_type >= 0) {
            printf("The  data_type as %d\n", data_type);
        } 

        if (count > 0) {
            printf("The count is %d bytes\n", count);
        } else {
			count = 1;
            printf("Set count as %d bytes\n", count);
        }

        if (interval > 0) {
            printf("The interval is %d ms\n", interval);
        } else {
			interval = 1000;
            printf("Set interval as %d ms\n", interval);
        }

		printf("wmbus tx %lu packets\n", count);

		wmbus_link_DTM_tx(data_len, data_type, count, interval);

		printf("tx finished.\n");
	} 
	else if (strcmp(argv[2], "rx") == 0){
		if (argc < 4){
			goto invalid;
		}

		if (strcmp(argv[3], "on") == 0){

			wmbus_link_DTM_rx(1);
		}
		else{
			wmbus_link_DTM_rx(0);
		}
		printf("Rx %s\n", argv[3]);	//javi
	}


	finish:
		return SHLCMD_HIST | SHLCMD_DONE;
	
	invalid:
		printf("Invalid parameters\n");
		printf("Usage:\n");
		printf("	wm dtm init [mode] [role]\n");
		printf("	wm dtm tx [len] [payload] [count] [interval]\n");
		printf("	wm dtm rx [on/off]\n");
		return SHLCMD_HIST | SHLCMD_DONE;
}
#endif	//WMBUS_DTM

#endif /* SHELL_WMBUS */
