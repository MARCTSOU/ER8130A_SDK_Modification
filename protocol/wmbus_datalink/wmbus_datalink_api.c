#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "wmbus_datalink_generic.h"
#include "wmbus_datalink_dll.h"
#include "wmbus_datalink_api.h"
#include "wise_gpio_api.h"
#include "platform_intf_rf.h"

#include "wmbus_datalink_fsm.h"
extern t_WMBUS_Config WMBUS_config;

#include "wise_radio_api.h"
extern uint8_t actChannel[RADIO_PHY_NUM];
extern uint8_t radioInited[RADIO_PHY_NUM];
extern uint8_t radioMode[RADIO_PHY_NUM];
extern uint8_t radioConfigured[RADIO_PHY_NUM];
extern int8_t defRadioIntf;
extern uint32_t wmbus_bufAddr;   //javi

//FW timer, scheduler event
#include "wise.h"
#include "wise_tick_api.h"

#include "core_event_def.h"

#include "wmbus_datalink_ring_buffer.h"

#include "wmbus_datalink_connection.h"
wmbus_connection_t* connection_p;
uint16_t wmbus_max_conn = 5;
uint16_t wmbus_max_tx_queue = 4;
uint16_t wmbus_max_buffer_len = 256;
bool wmbus_valid_en = 0;
bool wmbus_meter_only_accept_gw_packets = 1;

#define WMBUS_WHITELIST_MAX_NUM 200
WMBUS_whitelist_t wmbus_whitelist[WMBUS_WHITELIST_MAX_NUM] = {0};
uint16_t wmbus_whitelist_entry_num = 0;
WMBUS_whitelist_t *wmbus_whitelist_entry = NULL;

extern uint8_t wmbus_read_data[EACH_SIZE];
extern uint16_t wmbus_read_length;

#include "wmbus_datalink_dbg_msg_buf.h"
WMBUS_dbg_msg_buf_t wmbus_dbg_msg_buffer;

#if WMBUS_ENCRYPT
#include "wise_radio_wmbus_api.h"
#include "mbedtls/aes.h"
#include "mbedtls/cipher.h"
//#include "wise_radio_api.h"
#include "internal_radio_ctrl.h"
#include "util_crc.h"
#include "util.h"
#include "wise_wmbus_crypto/wise_wmbus_crypto.h"
#endif

#if DEBUG_BY_GPIO
#include "wise_gpio_api.h"
#endif

// callback function
//typedef void (*wmbus_link_data_cb_t)(uint32_t owner_id, const uint8_t *addr_p, uint8_t len);
static wmbus_link_data_cb_t g_payload_cb = NULL;

int32_t wmbus_link_register_data_cb(wmbus_link_data_cb_t cb){
    g_payload_cb = cb;

    return WISE_SUCCESS;
}

typedef void (*wmbus_link_connection_table_callback_t)(void);
static wmbus_link_connection_table_callback_t g_connection_table_cb = NULL;

void wmbus_link_connection_table_register_callback(wmbus_link_connection_table_callback_t cb){
    g_connection_table_cb = cb;
}

typedef void (*wmbus_link_valid_meter_callback_t)(const WMBUS_Address *dev_p, uint8_t *ret_p);
static wmbus_link_valid_meter_callback_t g_valid_meter_cb = NULL;

void wmbus_link_valid_meter_register_callback(wmbus_link_valid_meter_callback_t cb){
    g_valid_meter_cb = cb;
}

#if 0
//application handler
void demo_connection_table_handler(void){
    wmbus_link_print_connections();
}
void demo_valid_meter_handler(const WMBUS_Address *dev_p, uint8_t * ret_p){
    //GW should valid meter then return pass/fail (1/0)
    dump_raw("valid meter infor",dev_p, sizeof(WMBUS_Address));
    *ret_p = 1;
}

//Hook callback function to application
connection_table_register_callback(demo_connection_table_handler);
valid_meter_register_callback(demo_valid_meter_handler);
#endif


//refer to app_process.c
#if 0
/// Memory allocation for TX FIFO
__attribute__((aligned(FIFO_ALIGNMENT))) uint8_t tx_buffer[TX_FIFO_SIZE] = { 0x00 };

/// Receive FIFO
__attribute__((aligned(FIFO_ALIGNMENT))) uint8_t rx_fifo[RX_FIFO_SIZE] = { 0x00 };
#else
/// Memory allocation for TX FIFO
static uint8_t tx_buffer[TX_FIFO_SIZE] = {0};

/// Receive FIFO
//static uint8_t rx_fifo[RX_FIFO_SIZE] = {0};
#endif

uint16_t tx_length = 0;

static WMBUS_System_Params wmbus_params = {0};

uint8_t tpl_apl[TX_FIFO_SIZE];
uint8_t *enc_plain = NULL;
uint8_t mac_in[TX_FIFO_SIZE];
uint8_t mac_in_rx[TX_FIFO_SIZE];

uint8_t received_payload[256] = {0};
uint16_t received_payload_len = 0;
uint32_t pt_owner_id = 0;
uint8_t *pt_back = NULL;
uint16_t pt_back_len = 0;

#if WMBUS_ENCRYPT
uint8_t decrypt_data2APP[256] = {0};
uint8_t decrypt_data2APP_len = 0;
#endif


uint8_t wmbus_cryptoKey[16] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff};

uint32_t MTR_MCR=0x00000211;    //javi. to be removed
uint8_t MTR_ACC = 0x23;    //javi. to be removed

uint16_t WMBUSframe_Chars2MField(const char* manuf);
void WMBUSframe_MField2Chars(const uint16_t mfield, char* manuf);

void wmbus_link_default_parameters(void){
    //Configure role by wmbus_link_layer() or command line
    //wmbus_params.wmbus_role = WMBUS_GW;

    /* Flag that Meter is installed or not, if 1, Meter had been registered */
    //The flag should be 0 as factory default value
#ifdef WMBUS_DEMO_MTR_REGISTER
    wmbus_params.wmbus_is_installed = 0;
#else
    wmbus_params.wmbus_is_installed = 1;
#endif

    //stores the current mbus Mode.
    wmbus_params.wmbus_mode = WMBUS_MODE_T2;

    /* DLL */
    /// Constant for accessibility setting used in the app
    wmbus_params.wmbus_accessibility = WMBUS_ACCESSIBILITY_LIMITED_ACCESS;
    /* Note: It must be set to WMBUS_ACCESSIBILITY_UNLIMITED_ACCESS in GW role */
    
    // control function code
    wmbus_params.wmbus_function_code = WMBUS_FUNCTION_SND_NR;
    
    // control information field
    wmbus_params.wmbus_ci_field = WMBUS_CI_EN13757_3_APPLICATION_SHORT; //0x7A
    
    /// Access number for the WMBus protocol  generated randomly
    init_rand(wise_tick_get_counter());
    wmbus_params.wmbus_access_number = rand_cmwc() & 0xff ;
    wmbus_params.wmbus_access_number_tpl = rand_cmwc() & 0xff ;

    //wmbus_params.wmbus_manuf[3] = { 'E', 'S', 'M' }; //FLAG assigned for ESMT
    wmbus_params.wmbus_manuf[0] = 'E';
    wmbus_params.wmbus_manuf[1] = 'S';
    wmbus_params.wmbus_manuf[2] = 'M';
    
    // Identification number
    wmbus_params.wmbus_device_id = WMBUS_DEV_ID;  //BCD, 4 bytes
    
    // Version
    wmbus_params.wmbus_version = WMBUS_VERSION;
    
    // Device type
    wmbus_params.wmbus_device_type = WMBUS_DEVICE_WATER_METER;
    
    /* The parameters of C-filed */
    wmbus_params.wmbus_primary = 1;
    wmbus_params.wmbus_FCB = 0;
    wmbus_params.wmbus_FCV = 0;
    wmbus_params.wmbus_ACD = 0;
    wmbus_params.wmbus_DFC = 0;

    /* ELL */
    wmbus_params.ell.ci_field = WMBUS_CI_EXTENDED_LINK_LAYER1;    //0x8C
    //wmbus_params.ell.cc.raw = 0xA0;
    wmbus_params.ell.comm_control.detailed.x_extended_delay = 0;
    wmbus_params.ell.comm_control.detailed.r_repeated_access = 0;
    wmbus_params.ell.comm_control.detailed.a_accessibility = 0;
    wmbus_params.ell.comm_control.detailed.p_priority = 0;
    wmbus_params.ell.comm_control.detailed.h_hop_count = 0;
    wmbus_params.ell.comm_control.detailed.s_synchronized = 1;
    wmbus_params.ell.comm_control.detailed.d_response_delay = 0;
    wmbus_params.ell.comm_control.detailed.b_bidirectional = 1;
    wmbus_params.ell.access_number = wmbus_link_get_access_number();
    

    /* AFL: CI=0x90, AT=5 (MAC-8) */
    wmbus_params.afl.ci  = WMBUS_CI_AUTHENTICATION_FRAGMENTATION;   //0x90
    wmbus_params.afl.afll  = 0x0F;  //AFL-Length should be writen actually
    //wmbus_params.afl.fcl.raw = 0x2C00;
    wmbus_params.afl.fcl.detailed.fid = 0;
    wmbus_params.afl.fcl.detailed.kip = 0;
    wmbus_params.afl.fcl.detailed.macp = 1;
    wmbus_params.afl.fcl.detailed.mcrp = 1;
    wmbus_params.afl.fcl.detailed.mlp = 0;
    wmbus_params.afl.fcl.detailed.mclp = 1;
    wmbus_params.afl.fcl.detailed.mf = 0;
    //wmbus_params.afl.mcl.raw  = 0x25;
    wmbus_params.afl.mcl.detailed.at = 0x05;
    wmbus_params.afl.mcl.detailed.kimp = 0;
    wmbus_params.afl.mcl.detailed.mcmp = 1;
    wmbus_params.afl.mcl.detailed.mlmp = 0;

    wmbus_params.afl.mcr = MTR_MCR;

    /* STL / LTL (mode-7, CI=0x7A CI=0x5B) */
    wmbus_params.wmbus_security_mode = WMBUS_LINK_SM_7;

#if 0   //to be removed
    //wmbus_params.tpl.security_mode = 7;   //to remove
    if(wmbus_params.wmbus_role == WMBUS_METER){
        wmbus_params.wmbus_device_id = 0x80000001;  //Meter ID in TI

        wmbus_params.tpl.ci = WMBUS_CI_EN13757_3_APPLICATION_SHORT;     //0x7A;           /* Short Transport Layer */
    }
    else{   //GW
        wmbus_params.wmbus_device_id = 0x80000002;  //GW ID in TI

        wmbus_params.tpl.ci = WMBUS_CI_MBUS_DATA_TO_METER_LONG;     //5B    /* Long Transport Layer */
        wmbus_params.tpl.addr.manuf = WMBUSframe_Chars2MField(wmbus_params.wmbus_manuf);
        wmbus_params.tpl.addr.dev_id = 0x80000001; //Rx_DLL_HDR.address.dev_id;  //The ID of Meter
        wmbus_params.tpl.addr.version = wmbus_params.wmbus_version;
        wmbus_params.tpl.addr.dev_type = wmbus_params.wmbus_device_type;
    }
#endif

    //Not use wmbus_params.tpl.acc yet to create packet
    //wmbus_params.tpl.acc = wmbus_get_access_number_tpl();
    wmbus_params.tpl.sts = 0x00;
    
    if(wmbus_params.wmbus_security_mode == 0){
        wmbus_params.tpl.conf_word.mode_0_0.hop_counter = 0;
        wmbus_params.tpl.conf_word.mode_0_0.repeated_access = 0;
        wmbus_params.tpl.conf_word.mode_0_0.content_message = 0;
        wmbus_params.tpl.conf_word.mode_0_0.mode = 0;
        wmbus_params.tpl.conf_word.mode_0_0.synchronized = 0;
        wmbus_params.tpl.conf_word.mode_0_0.accessibility = wmbus_params.wmbus_accessibility;
    }
    else if(wmbus_params.wmbus_security_mode == 5){
        wmbus_params.tpl.conf_word.mode_0_5.hop_counter = 0;
        wmbus_params.tpl.conf_word.mode_0_5.repeated_access = 0;
        wmbus_params.tpl.conf_word.mode_0_5.content_message = 0;
        wmbus_params.tpl.conf_word.mode_0_5.num_of_enc_blocks = 2; //this will be updated after encrypt
        wmbus_params.tpl.conf_word.mode_0_5.mode = 5;
        wmbus_params.tpl.conf_word.mode_0_5.synchronized = 0;
        wmbus_params.tpl.conf_word.mode_0_5.accessibility = wmbus_params.wmbus_accessibility;
    }
    else if(wmbus_params.wmbus_security_mode == 7){
        //wmbus_params.tpl.conf_word.raw = 0x0720;  /* LSB-first: 20 07 */
        wmbus_params.tpl.conf_word.mode_0_7.content_index = 0;
        wmbus_params.tpl.conf_word.mode_0_7.tpl_padding = 0;
        wmbus_params.tpl.conf_word.mode_0_7.enc_blocks_16B = 2; //this will be updated after encrypt
        wmbus_params.tpl.conf_word.mode_0_7.sec_mode = 7;
        wmbus_params.tpl.conf_word.mode_0_7.counter_size = 0;
        wmbus_params.tpl.conf_word.mode_0_7.content_message = 0;
    }

    //wmbus_params.tpl.conf_ext.raw  = 0x10;    /* CFE */
    wmbus_params.tpl.conf_ext.detailed.key_id = 0;
    wmbus_params.tpl.conf_ext.detailed.kdf_selection = 1;
    wmbus_params.tpl.conf_ext.detailed.version_flag = 0;

    //printf("wmbus_params.ell.cc.raw =0x%x, wmbus_params.afl.fcl.raw=0x%x, wmbus_params.afl.mcl.raw=0x%x, wmbus_params.tpl.conf_word.raw=0x%x, wmbus_params.tpl.conf_ext.raw=0x%x\n", 
    //wmbus_params.ell.cc.raw, wmbus_params.afl.fcl.raw, wmbus_params.afl.mcl.raw, wmbus_params.tpl.conf_word.raw, wmbus_params.tpl.conf_ext.raw);  //javi
}

//Tx_DLL_HDR => the last sent out packet
//Rx_DLL_HDR => the last received packet
WMBUS_dll_header_t Rx_DLL_HDR = {0};
WMBUS_ell_short_header_t Rx_ELL_HDR = {0};
WMBUS_afl_header_t Rx_AFL_HDR = {0};
WMBUS_stl_header_t Rx_STL_HDR = {0};
WMBUS_ltl_header_t Rx_LTL_HDR = {0};

WMBUS_dll_header_t Tx_DLL_HDR = {0};
WMBUS_ell_short_header_t Tx_ELL_HDR = {0};
//AFL header is dynamic, so Tx_AFL_HDR should not exist
//WMBUS_afl_header_t Tx_AFL_HDR = {0};
WMBUS_stl_header_t Tx_STL_HDR = {0};
WMBUS_ltl_header_t Tx_LTL_HDR = {0};

/* Application notify link layer that GW has data to send out or not */
extern uint8_t flag_GW_request;
extern uint8_t flag_ACC_DMD;

//drive key should be moved to other place
uint8_t Kenc[16] = {0};
uint8_t Kmac[16] ={0};
uint8_t Lenc[16] = {0};
uint8_t Lmac[16] ={0};   

/* bit helpers */
static int FCL_HAS_MCL(uint16_t fcl){ return (fcl & (1u<<13)) != 0; }
static int FCL_HAS_MCR(uint16_t fcl){ return (fcl & (1u<<11)) != 0; }
static int FCL_HAS_ML (uint16_t fcl){ return (fcl & (1u<<12)) != 0; }
static int FCL_HAS_KI (uint16_t fcl){ return (fcl & (1u<<9 )) != 0; }
static int FCL_HAS_MAC(uint16_t fcl){ return (fcl & (1u<<10)) != 0; }

static uint8_t MCL_AT(uint8_t at){ return (uint8_t)(at & 0x0F); }

void debugCurTime(){
    uint32_t now = wise_get_tu();
    
    printf("[%d.%04d] ", now/10000, (now%10000));
}

void wmbus_link_syncTimeoutProc(void* pData){
    WISE_DECLARE_CRITICAL;
    WISE_ENTER_CRITICAL();

	wise_tick_delay_us(1);

    if(wmbus_link_get_role() == WMBUS_GW){
        WMBUS_event_t FAC_event_tmp = *(WMBUS_event_t *) pData;

		if(wmbus_link_gw_find_WL_by_ID(FAC_event_tmp.device_id)){
            //printf("wmbus_whitelist_entry=%d, WMBUS_config.sub_state=%d, wmbus_whitelist_entry->sub_state=%d\n", wmbus_whitelist_entry, WMBUS_config.sub_state, wmbus_whitelist_entry->sub_state);
            if(FAC_event_tmp.event == WMBUS_FAC_TIMER){
                //GW will back to standby in this case 
			    WMBUS_config.sub_state = W4_RSP_RX;
			}
			else{
                WMBUS_config.sub_state = wmbus_whitelist_entry->sub_state;
			}
		}
		else{
            printf("Whitelist does not find device_id=%d\n", FAC_event_tmp.device_id);
		}

    	wmbus_link_fsm(FAC_event_tmp.event);
    }
    else{
    	wmbus_link_fsm(*((uint8_t*) pData));
	}

	wmbus_link_gpio_toggle(6);	//GW, session T.O.

    WISE_EXIT_CRITICAL();
}


void wmbus_link_syncTxProc(void* pData){
    WISE_DECLARE_CRITICAL;
    WISE_ENTER_CRITICAL();

	wmbus_link_tx_packet_directly();

    WISE_EXIT_CRITICAL();
}

void wmbus_link_syncRxProc(void* pData){
    WISE_DECLARE_CRITICAL;
    WISE_ENTER_CRITICAL();

    platform_rf_start_rx();

    wmbus_link_gpio_toggle(11);   //MTR, start Rx

    WISE_EXIT_CRITICAL();
}

void wmbus_link_syncRxTimeoutProc(void* pData){
    WISE_DECLARE_CRITICAL;
    WISE_ENTER_CRITICAL();

    platform_rf_stop_rx();

    wmbus_link_gpio_toggle(12);   //MTR, Rx T.O.

    //TODO: Trigger FSM state like as WMBUS_RX_TIMEOUT or WMBUS_DEC_TIMER
    //Note: need do nothing here to avoid stuck that is strange
	wise_tick_delay_us(1);
	wmbus_link_fsm(*((uint8_t*) pData));

    WISE_EXIT_CRITICAL();
}

void dump_byte(uint8_t* p_dump, int length){
    int i = 0;
    printf("dump_byte(%d): ", length);
    for (i = 0; i < length; i++) {
        if (i % 16 == 0) {
            printf("[0x%02X ", p_dump[i]);
        } else if (i % 16 == 8) {
            printf("| 0x%02X ", p_dump[i]);
        } else if (i % 16 == 15 || i == length - 1) {
            printf("0x%02X]\n", p_dump[i]);
        } else {
            printf("0x%02X ", p_dump[i]);
        }
    }
    printf("\n");
}

void dump_raw(const char *tag, uint8_t *p_dump, int length){
    int i = 0;
    printf("%s (%lu): \n", tag, length);
    for (i = 0; i < length; i++) {
        if (i % 16 == 0) {
            printf("[0x%02X ", p_dump[i]);
        } else if (i % 16 == 8) {
            printf("| 0x%02X ", p_dump[i]);
        } else if (i % 16 == 15 || i == length - 1) {
            printf("0x%02X]\n", p_dump[i]);
        } else {
            printf("0x%02X ", p_dump[i]);
        }
    }
    printf("\n");
}

void wmbus_link_trigger_fsm_event(uint8_t fsm_event){
    wmbus_link_fsm(fsm_event);
}

uint8_t wmbus_link_gw_check_access_number(void){
    //printf("%s()\n", __func__);//javi
#if 0
    printf("Tx: wmbus_params.wmbus_security_mode=%d, self access_number_tpl= 0x%x, ELL-ACC = 0x%x, STL-ACC = 0x%x,  LTL-ACC = 0x%x\n", 
    wmbus_params.wmbus_security_mode, wmbus_link_get_access_number_tpl(), Tx_ELL_HDR.access_number, Tx_STL_HDR.access_number, Tx_LTL_HDR.access_number);//javi.dbg

    printf("Tx: connection_p->tx_security_modet=%d,  connection_p->tx_access_number = 0x%x, connection_p->tx_access_number_tpl = 0x%x\n", 
    connection_p->tx_security_mode, connection_p->tx_access_number , connection_p->tx_access_number_tpl);//javi.dbg
    
    printf("Rx: wmbus_params.tpl.security_mode=%d, self access_number = 0x%x, ELL-ACC = 0x%x, STL-ACC = 0x%x,  LTL-ACC = 0x%x\n", 
    wmbus_params.tpl.security_mode, wmbus_link_get_access_number(), Rx_ELL_HDR.access_number, Rx_STL_HDR.access_number, Rx_LTL_HDR.access_number);//javi.dbg
#endif
    if(wmbus_whitelist_entry->tx_security_mode == 5){
        if(wmbus_whitelist_entry->gw2meter_access_number_tpl != Rx_STL_HDR.access_number){
            return 0;
        }
    }
    else{   //mode 0/7
        if(wmbus_whitelist_entry->gw2meter_access_number != Rx_ELL_HDR.access_number){
            return 0;
        }
        //TODO: TPL-ACC check should be implemented in the APP layer
    }
    //printf("ACC pass\n");//javi
    return 1;
}

uint8_t wmbus_link_meter_check_access_number(void){
    //printf("%s()\n", __func__);//javi
#if 0
    printf("Tx: wmbus_params.wmbus_security_mode=%d, self access_number_tpl= 0x%x, ELL-ACC = 0x%x, STL-ACC = 0x%x,  LTL-ACC = 0x%x\n", 
    wmbus_params.wmbus_security_mode, wmbus_link_get_access_number_tpl(), Tx_ELL_HDR.access_number, Tx_STL_HDR.access_number, Tx_LTL_HDR.access_number);//javi.dbg

    printf("Tx: connection_p->tx_security_modet=%d,  connection_p->tx_access_number = 0x%x, connection_p->tx_access_number_tpl = 0x%x\n", 
    connection_p->tx_security_mode, connection_p->tx_access_number , connection_p->tx_access_number_tpl);//javi.dbg
    
    printf("Rx: wmbus_params.tpl.security_mode=%d, self access_number = 0x%x, ELL-ACC = 0x%x, STL-ACC = 0x%x,  LTL-ACC = 0x%x\n", 
    wmbus_params.tpl.security_mode, wmbus_link_get_access_number(), Rx_ELL_HDR.access_number, Rx_STL_HDR.access_number, Rx_LTL_HDR.access_number);//javi.dbg
#endif
    if(wmbus_params.wmbus_security_mode == 5){
        if(wmbus_link_get_access_number_tpl() != Rx_LTL_HDR.access_number){
            return 0;
        }
    }
    else{   //mode 0/7
        if(wmbus_link_get_access_number() != Rx_ELL_HDR.access_number){
            return 0;
        }

        //TODO: TPL-ACC check should be implemented in the APP layer
    }
    //printf("ACC pass\n");//javi
    return 1;
}

void wmbus_link_check_FCV(WMBUS_function_code_t func_code){
    switch(func_code){
        case WMBUS_FUNCTION_SND_NKE:
        case WMBUS_FUNCTION_SND_NR:
        case WMBUS_FUNCTION_SND_UD3:
        case WMBUS_FUNCTION_SND_IR:
        case WMBUS_FUNCTION_ACC_NR:
        case WMBUS_FUNCTION_ACC_DMD:
            wmbus_params.wmbus_FCV = 0;
            break;

        case WMBUS_FUNCTION_REQ_UD1:
        case WMBUS_FUNCTION_REQ_UD2:
            wmbus_params.wmbus_FCV = 1;
            break;

        default:
            //WMBUS_FUNCTION_SND_UD = 0x3,  /**< SND-UD/SND-UD2 */
            /*
                Not decide the FCV value here,
                because the function codes of both SND-UD and SND-UD2 are the same: 0x03,
            */
            //FCV = 0 for SND-UD
            //FCV = 1 for SND-UD2
#if 0
            //For TI testing, this must be removed
            wmbus_params.wmbus_FCV = 1;
printf("FCB=%d\n", wmbus_params.wmbus_FCB);    //javi
            wmbus_toggle_FCB();
printf("toggle FCB=%d\n", wmbus_params.wmbus_FCB);    //javi
            //For TI testing, this must be removed
#endif
            break;
    }
    //printf("%s(), FCV=%d, FCB=%d\n", __func__, wmbus_params.wmbus_FCV, wmbus_params.wmbus_FCB);    //javi
}

uint8_t wmbus_link_is_empty_packet(WMBUS_function_code_t func_code){
    uint8_t is_empty = 0;
    switch(func_code){
        case WMBUS_FUNCTION_SND_NKE:
        case WMBUS_FUNCTION_ACC_NR:
//        case WMBUS_FUNCTION_ACC_DMD:
        case WMBUS_FUNCTION_REQ_UD1:
        case WMBUS_FUNCTION_REQ_UD2:
//        case WMBUS_FUNCTION_ACK:
        case WMBUS_FUNCTION_NACK:
//        case WMBUS_FUNCTION_CNF_IR:
            is_empty = 1;
            break;

        case WMBUS_FUNCTION_SND_UD:
        case WMBUS_FUNCTION_SND_NR:
        case WMBUS_FUNCTION_SND_UD3:
//        case WMBUS_FUNCTION_SND_IR:
//        case WMBUS_FUNCTION_RSP_UD:
            is_empty = 0;
            break;

        //function code is 0x06
        case WMBUS_FUNCTION_SND_IR:
            //case WMBUS_FUNCTION_CNF_IR:
            if(wmbus_params.wmbus_primary == 1){
                //The function code should be SND_IR
                is_empty = 0;
            }
            else{
                //The function code should be CNF_IR
                is_empty = 1;
            }
            break;

        //function code is 0x08
        case WMBUS_FUNCTION_ACC_DMD:
            //case WMBUS_FUNCTION_RSP_UD:
            if(wmbus_params.wmbus_primary == 1){
                //The function code should be ACC_DMD
                is_empty = 1;
            }
            else{
                //The function code should be RSP_UD
                is_empty = 0;
            }
            break;



        default:
            break;
    }
    printf("%s(), is_empty=%d\n", __func__, is_empty);    //javi
    return is_empty;
}

uint8_t wmbus_link_is_from_MTR_primary(WMBUS_function_code_t func_code){
    uint8_t is_from_MTR = 0;
    switch(func_code){
        case WMBUS_FUNCTION_SND_NR:
        case WMBUS_FUNCTION_ACC_NR:
        case WMBUS_FUNCTION_SND_IR:
        case WMBUS_FUNCTION_ACC_DMD:
			is_from_MTR = 1;
			break;

		default:
			break;
    }
    printf("%s(), is_from_MTR=%d\n", __func__, is_from_MTR);    //javi

	return is_from_MTR;
}

uint8_t wmbus_link_get_role(void){
    return wmbus_params.wmbus_role;
}

int32_t wmbus_link_set_role(WMBUS_LINK_role_t role){
    
    wmbus_params.wmbus_role = role;

    return WISE_SUCCESS;
}

uint8_t wmbus_link_get_is_installed(void){
    return wmbus_params.wmbus_is_installed;
}

void wmbus_link_set_is_installed(uint8_t is_installed){
    wmbus_params.wmbus_is_installed = is_installed;
}

wmbus_mode_t wmbus_link_get_mode(void){
    return wmbus_params.wmbus_mode;
}

int32_t wmbus_link_set_mode(WMBUS_LINK_mode_t mode)
{
    if((mode != WMBUS_LINK_MODE_T1) && (mode != WMBUS_LINK_MODE_T2))
        return WISE_FAIL;
    
    wmbus_params.wmbus_mode = mode;

    return WISE_SUCCESS;
}

uint8_t wmbus_link_mode_is_unidirection(wmbus_mode_t mode){
    if((mode == WMBUS_MODE_S1) || (mode == WMBUS_MODE_T1) ||(mode == WMBUS_MODE_C1)){
        return 1;
    }
    else{
        return 0;
    }
}

WMBUS_accessibility_t wmbus_link_get_accessibility(void){
    return wmbus_params.wmbus_accessibility;
}

void wmbus_link_set_accessibility(WMBUS_accessibility_t accessibility){
    wmbus_params.wmbus_accessibility = accessibility;
}

WMBUS_function_code_t wmbus_link_get_func_code(void){
    if(wmbus_link_get_role() == WMBUS_GW){
        return wmbus_whitelist_entry->gw2meter_function_code;
    }
    else{
        return wmbus_params.wmbus_function_code;
    }
}

void wmbus_link_set_func_code(WMBUS_function_code_t func_code){
    //printf("set func_code: 0x%x\n", func_code); //javi
    if(wmbus_link_get_role() == WMBUS_GW){
        wmbus_whitelist_entry->gw2meter_function_code = func_code;
    }
    else{
        wmbus_params.wmbus_function_code = func_code;
    }
    wmbus_link_check_FCV(func_code);
}

WMBUS_ci_field_t wmbus_link_get_ci_field(void){
    return wmbus_params.wmbus_ci_field;
}

void wmbus_link_set_ci_field(WMBUS_ci_field_t ci_field){
    //printf("set ci_field: 0x%x\n", ci_field);   //javi
    wmbus_params.wmbus_ci_field = ci_field;
}

WMBUS_ci_field_t wmbus_link_get_tpl_ci_field(void){
    return wmbus_params.tpl.ci;
}

void wmbus_link_set_tpl_ci_field(WMBUS_ci_field_t ci_field){
    //printf("set ci_field: 0x%x\n", ci_field);   //javi
    wmbus_params.tpl.ci = ci_field;
}


uint8_t wmbus_link_get_access_number(void){
    if(wmbus_link_get_role() == WMBUS_GW){
        return wmbus_whitelist_entry->gw2meter_access_number;
    }
    else{
        return wmbus_params.wmbus_access_number;
    }
}

void wmbus_link_set_access_number(uint8_t access_number){
    if(wmbus_link_get_role() == WMBUS_GW){
        wmbus_whitelist_entry->gw2meter_access_number = access_number;
    }
    else{
        wmbus_params.wmbus_access_number = access_number;
    }
}

void wmbus_link_plus_one_access_number(void){
    if(wmbus_link_get_role() == WMBUS_GW){
        wmbus_whitelist_entry->gw2meter_access_number ++;
    }
    else{
        wmbus_params.wmbus_access_number ++;
    }
}

uint8_t wmbus_link_get_access_number_tpl(void){
    if(wmbus_link_get_role() == WMBUS_GW){
        return wmbus_whitelist_entry->gw2meter_access_number_tpl;
    }
    else{
        return wmbus_params.wmbus_access_number_tpl;
    }
}

void wmbus_link_set_access_number_tpl(uint8_t access_number_tpl){
    if(wmbus_link_get_role() == WMBUS_GW){
        wmbus_whitelist_entry->gw2meter_access_number_tpl = access_number_tpl;
    }
    else{
        wmbus_params.wmbus_access_number_tpl = access_number_tpl;
    }
}

void wmbus_link_plus_one_access_number_tpl(void){
    if(wmbus_link_get_role() == WMBUS_GW){
        wmbus_whitelist_entry->gw2meter_access_number_tpl ++;
    }
    else{
        wmbus_params.wmbus_access_number_tpl ++;
    }
}

void wmbus_link_set_primary(uint8_t primary){
    //printf("set primary: 0x%x\n", primary);   //javi
    wmbus_params.wmbus_primary = primary;
}

uint8_t wmbus_link_get_FCB(void){
    return wmbus_params.wmbus_FCB;
}

void wmbus_link_set_FCB(uint8_t FCB){
    //printf("set FCB: 0x%x\n", FCB);   //javi
    wmbus_params.wmbus_FCB = FCB;
}

void wmbus_link_toggle_FCB(void){
    wmbus_params.wmbus_FCB ^= 1;
}

uint8_t wmbus_link_get_FCV(void){
    return wmbus_params.wmbus_FCV;
}

void wmbus_link_set_FCV(uint8_t FCV){
    //printf("set FCV: 0x%x\n", FCV);   //javi
    wmbus_params.wmbus_FCV = FCV;
}

uint8_t wmbus_link_get_ACD(void){
    return wmbus_params.wmbus_ACD;
}

void wmbus_link_set_ACD(uint8_t ACD){
    //printf("set ACD: 0x%x\n", ACD);   //javi
    wmbus_params.wmbus_ACD = ACD;
}

char* wmbus_link_get_manfu(void){
    return wmbus_params.wmbus_manuf;
}

void wmbus_link_set_manfu(char* manuf){
    for(int i=0; i < 3; i++){
    	wmbus_params.wmbus_manuf[i] = manuf[i];
    	//printf("wmbus_manuf[%d]=%c\n", i, wmbus_params.wmbus_manuf[i]);	//javi
    }
}

uint32_t wmbus_link_get_device_ID(void){
    return wmbus_params.wmbus_device_id;
}

void wmbus_link_set_device_ID(uint32_t device_id){
    //printf("set ID: 0x%x\n", device_id);   //javi
    wmbus_params.wmbus_device_id = device_id;
}

uint8_t wmbus_link_get_version(void){
    return wmbus_params.wmbus_version;
}

void wmbus_link_set_version(uint8_t version){
    //printf("set version: 0x%x\n", version);   //javi
    wmbus_params.wmbus_version = version;
}

WMBUS_device_type_t wmbus_link_get_device_type(void){
    return wmbus_params.wmbus_device_type;
}

void wmbus_link_set_device_type(WMBUS_device_type_t new_device_type){
    wmbus_params.wmbus_device_type = new_device_type;
}
void wmbus_link_api_dump_last_tx_pkt(void){
    //tx_buffer[0]: L-field
	dump_byte(tx_buffer, tx_buffer[0] + 1);
}

uint8_t wmbus_link_get_flag_GW_request(void){
    return flag_GW_request;
}

void wmbus_link_set_flag_GW_request(uint8_t _data){
    //printf("set flag_GW_request: 0x%x\n", _data);   //javi
    flag_GW_request = _data;
}

WMBUS_LINK_security_mode_t wmbus_link_get_security_mode(void){
    return wmbus_params.wmbus_security_mode;
}

int32_t wmbus_link_set_security_mode(WMBUS_LINK_security_mode_t security_mode){
    //printf("set wmbus_security_mode: 0x%x\n", security_mode);   //javi
    wmbus_params.wmbus_security_mode = security_mode;

    return WISE_SUCCESS;
}

uint8_t* wmbus_link_get_encrypt_key(void){
    return wmbus_cryptoKey;
}

int32_t wmbus_link_set_encrypt_key(const uint8_t* newKey){
    memcpy(wmbus_cryptoKey, newKey, 16);
    wise_wmbus_crypto_set_key(wmbus_cryptoKey);
    return WISE_SUCCESS;
}


#if 0
uint32_t wmbus_getMeterLimitedAccRxStart(bool slowMode){
  uint32_t return_value = 0UL;
  switch (wmbus_mode) {
    case WMBUS_MODE_S:
    case WMBUS_MODE_R2:
      return_value = 3000UL;
      break;
    case WMBUS_MODE_T_METER:
    case WMBUS_MODE_T_COLLECTOR:
      return_value = 2000UL;
      break;
    case WMBUS_MODE_C:
    case WMBUS_MODE_F:
      if (slowMode) {
        return_value = 999500UL;
      } else {
        return_value = 99500UL;
      }
      break;
    case WMBUS_MODE_N_24:
      return_value = 2099500UL;
      break;
    case WMBUS_MODE_N_48:
    case WMBUS_MODE_N_192:
      return_value = 1099500UL;
      break;
    default:
      break;
  }
  return return_value;
}

uint32_t wmbus_getMeterLimitedAccRxStop(bool slowMode){
  uint32_t return_value = 0UL;
  switch (wmbus_mode) {
    case WMBUS_MODE_S:
    case WMBUS_MODE_R2:
      return_value = 50000UL;
      break;
    case WMBUS_MODE_T_METER:
    case WMBUS_MODE_T_COLLECTOR:
      return_value = 3000UL;
      break;
    case WMBUS_MODE_C:
    case WMBUS_MODE_F:
      if (slowMode) {
        return_value = 1000500UL;
      } else {
        return_value = 100500UL;
      }
      break;
    case WMBUS_MODE_N_24:
      return_value = 2100500UL;
      break;
    case WMBUS_MODE_N_48:
    case WMBUS_MODE_N_192:
      return_value = 1100500UL;
      break;
    default:
      break;
  }
  return return_value;
}
#endif

uint16_t WMBUSframe_Chars2MField(const char* manuf){
  uint16_t code = 0;

  if (manuf != NULL) {
    code = (uint16_t)((manuf[0] - 64) << 10);
    code |= (uint16_t)((manuf[1] - 64) << 5);
    code |= (uint16_t)(manuf[2] - 64);
  }
  return code;
}

void WMBUSframe_MField2Chars(const uint16_t mfield, char* manuf){
  if (manuf != NULL) {
    manuf[0] = ((mfield >> 10) & 0x1F) + 64;
    manuf[1] = ((mfield >> 5) & 0x1F) + 64;
    manuf[2] = ((mfield >> 0) & 0x1F) + 64;
  }
}

uint8_t WMBUSframe_addPayloadI8(uint8_t *buffer,
                                WMBUSframe_dibFunction_t dibFunction,
                                uint8_t vib,
                                int8_t value)
{
  if (buffer == NULL) {
    return 0;
  }
  buffer[0] = (uint8_t)((dibFunction << 4) + 1);   //DIF=1 is int8
  buffer[1] = vib;
  memcpy(buffer + 2, &value, 1);
  return 3;
}

uint8_t WMBUSframe_addPayloadI16(uint8_t *buffer,
                                 WMBUSframe_dibFunction_t dibFunction,
                                 uint8_t vib,
                                 int16_t value)
{
  if (buffer == NULL) {
    return 0;
  }
  buffer[0] = (uint8_t)((dibFunction << 4) + 2);   //DIF=2 is int16
  buffer[1] = vib;
  memcpy(buffer + 2, &value, 2);
  return 4;
}

uint8_t WMBUSframe_addPayloadI32(uint8_t *buffer,
                                 WMBUSframe_dibFunction_t dibFunction,
                                 uint8_t vib,
                                 int32_t value)
{
  if (buffer == NULL) {
    return 0;
  }
  buffer[0] = (uint8_t)((dibFunction << 4) + 4);   //DIF=4 is int32
  buffer[1] = vib;
  memcpy(buffer + 2, &value, 4);
  //dump_byte(buffer, 6);    //javi
  return 6;
}

uint16_t wmbus_link_add_idle_filler(uint8_t *buffer, uint16_t fillerLength){
  if (buffer == NULL) {
    return 0;
  }
  memset(buffer, 0x2f, fillerLength);
  return fillerLength;
}

void wmbus_link_dump_connection_table(void){
    wmbus_link_print_connections();
}

void wmbus_link_dump_debug_message(void){
     wmbus_link_dump_dbg_msg(&wmbus_dbg_msg_buffer);
}

void wmbus_link_clear_debug_message(void){
     wmbus_link_clear_dbg_msg(&wmbus_dbg_msg_buffer);
}

// packet assembler
void print_wmbus_dll_header(const WMBUS_dll_header_t *header) {
    printf("This is DLL header, Length Field: %u\n", header->len_field);

    printf("Control Field (Raw): 0x%02X\n", header->c_field.raw);

    printf("Control Field (Detailed):\n");
    printf("  Function Code: %u\n", header->c_field.detailed.function_code);
    printf("  FCV/DCF: %s\n", header->c_field.detailed.fcv_dfc ? "true" : "false");
    printf("  FCB/ACD: %s\n", header->c_field.detailed.fcb_acd ? "true" : "false");
    printf("  Primary Station: %s\n", header->c_field.detailed.primary ? "true" : "false");
    printf("  Reserved Bit: %u\n", header->c_field.detailed.res);

    printf("Address Field (Detailed):\n");
    printf("  Manufacturer: 0x%04X\n", header->address.manuf);
    printf("  Device ID: 0x%08X\n", header->address.dev_id);
    printf("  Version: 0x%x\n", header->address.version);
    printf("  Device Type: 0x%x\n", header->address.dev_type);
}

void print_wmbus_ell_header(const WMBUS_ell_short_header_t  *header) {
    printf("This is ELL header, CI Field: 0x%02X\n", header->ci_field);

    printf("Communication Control Field (Raw): 0x%X\n", header->comm_control.raw);

    printf("Control Field (Detailed):\n");
    printf("TODO\n");

    printf("ELL Access Number: 0x%x\n", header->access_number);
}

void print_wmbus_stl_header(const WMBUS_stl_header_t *header, uint8_t sec_mode) {
    printf("STL CI Field: 0x%02X\n", header->ci_field);
    printf("STL Access Number: 0x%x\n", header->access_number);
    printf("STL Status: 0x%02X\n", header->status);

    printf("STL Config Word (Raw): 0x%04X\n", header->conf_word.raw);
#if 0   //TODO.javi
    if(sec_mode == 0){

    }
    else if(sec_mode == 5){
    printf("Config Word (Detailed):\n");
    printf("  Hop Counter: %s\n", header->conf_word.mode_0_5.hop_counter ? "true" : "false");
    printf("  Repeated Access: %s\n", header->conf_word.mode_0_5.repeated_access ? "true" : "false");
    printf("  Content of Message: %u\n", header->conf_word.mode_0_5.content_message);
    printf("  Number of Encoded Blocks: %u\n", header->conf_word.mode_0_5.num_of_enc_blocks);
    printf("  Mode: %u\n", header->conf_word.mode_0_5.mode);
    printf("  Synchronized: %s\n", header->conf_word.mode_0_5.synchronized ? "true" : "false");
    printf("  Accessibility: %u\n", header->conf_word.mode_0_5.accessibility);

    else if(sec_mode == 7){
    printf("Config Word (Detailed):\n");
    printf("  Content index: 0x%02X\n", header->conf_word.mode_0_7.content_index);
    printf("  TPL padding: %s\n", header->conf_word.mode_0_7.tpl_padding ? "true" : "false");
    printf("  Number of Encoded blocks: %d\n", header->conf_word.mode_0_7.enc_blocks_16B);
    printf("  Security mode: %d\n", header->conf_word.mode_0_7.sec_mode);
    printf("  Counter size: %d\n", header->conf_word.mode_0_7.counter_size);
    printf("  Content of Message: %d\n", header->conf_word.mode_0_7.content_message);
    }
#endif

    if(sec_mode == 7){
        printf("STL Config. field extension (Raw): 0x%02X\n", header->conf_ext.raw);
        printf("  Key ID: 0x%02X\n", header->conf_ext.detailed.key_id);
        printf("  KDF-Selection: 0x%02X\n", header->conf_ext.detailed.kdf_selection);
        printf("  Version: 0x%02X\n", header->conf_ext.detailed.version_flag);
    }
}

void print_wmbus_ltl_header(const WMBUS_ltl_header_t *header, uint8_t sec_mode) {
    printf("LTL CI Field: 0x%02X\n", header->ci_field);
    printf("LTL Manufacturer: 0x%04X\n", header->ltl_address.manufacturer);
    printf("LTL Device ID: 0x%08X\n", header->ltl_address.id);
    printf("LTL Version: %u\n", header->ltl_address.version);
    printf("LTL Device Type: %u\n", header->ltl_address.device_type);
    printf("LTL Access Number: 0x%02X\n", header->access_number);
    printf("LTL Status: 0x%02X\n", header->status);
    printf("LTL Config Word (Raw): 0x%04X\n", header->conf_word.raw);

#if 0   //TODO.javi
    if(sec_mode == 0){

    }
    else if(sec_mode == 5){
    printf("Config Word (Detailed):\n");
    printf("  Hop Counter: %s\n", header->conf_word.mode_0_5.hop_counter ? "true" : "false");
    printf("  Repeated Access: %s\n", header->conf_word.mode_0_5.repeated_access ? "true" : "false");
    printf("  Content of Message: %u\n", header->conf_word.mode_0_5.content_message);
    printf("  Number of Encoded Blocks: %u\n", header->conf_word.mode_0_5.num_of_enc_blocks);
    printf("  Mode: %u\n", header->conf_word.mode_0_5.mode);
    printf("  Synchronized: %s\n", header->conf_word.mode_0_5.synchronized ? "true" : "false");
    printf("  Accessibility: %u\n", header->conf_word.mode_0_5.accessibility);

    else if(sec_mode == 7){
    printf("Config Word (Detailed):\n");
    printf("  Content index: 0x%02X\n", header->conf_word.mode_0_7.content_index);
    printf("  TPL padding: %s\n", header->conf_word.mode_0_7.tpl_padding ? "true" : "false");
    printf("  Number of Encoded blocks: %d\n", header->conf_word.mode_0_7.enc_blocks_16B);
    printf("  Security mode: %d\n", header->conf_word.mode_0_7.sec_mode);
    printf("  Counter size: %d\n", header->conf_word.mode_0_7.counter_size);
    printf("  Content of Message: %d\n", header->conf_word.mode_0_7.content_message);
    }
#endif

    if(sec_mode == 7){
        printf("LTL Config. field extension (Raw): 0x%02X\n", header->conf_ext.raw);
        printf("  Key ID: 0x%02X\n", header->conf_ext.detailed.key_id);
        printf("  KDF-Selection: 0x%02X\n", header->conf_ext.detailed.kdf_selection);
        printf("  Version: 0x%02X\n", header->conf_ext.detailed.version_flag);
    }
}

static void setup_dll_header_for_silabs(void *buffer, bool is_frame_b, uint16_t frame_length, WMBUS_function_code_t function_code, bool primary, bool fcv_dfc, bool fcb_acd){
    WMBUS_dll_header_t *dll_header = (WMBUS_dll_header_t*)buffer;
    memset(dll_header, 0, sizeof(WMBUS_dll_header_t));//clear the header
    dll_header->c_field.detailed.primary = primary;
    dll_header->c_field.detailed.fcb_acd = fcb_acd;
    dll_header->c_field.detailed.fcv_dfc = fcv_dfc;
    dll_header->c_field.detailed.function_code = function_code;
    dll_header->address.manuf = WMBUSframe_Chars2MField(wmbus_params.wmbus_manuf);
    dll_header->address.dev_id = wmbus_params.wmbus_device_id;
    dll_header->address.version = wmbus_params.wmbus_version;
    dll_header->address.dev_type = wmbus_params.wmbus_device_type;

    frame_length -= 1; //l field shouldn't be counted
    if ( is_frame_b ) {
        if ( frame_length < 125 ) {
            dll_header->len_field = (uint8_t)(frame_length + 2); //2block, 1 crc
        } else {
            dll_header->len_field = (uint8_t)(frame_length + 4); //3block, 2 crc
        }
    } else {
        dll_header->len_field = (uint8_t)frame_length;
    }

    //dump_byte(dll_header, sizeof(WMBUS_dll_header_t));	//javi
    //print_wmbus_dll_header(dll_header);     //javi

}

static uint16_t setup_stl_header_for_silabs(void *buffer, uint8_t mode, uint8_t ci_field, uint8_t access_number, WMBUS_accessibility_t accessibility, bool synchronized, void *payload, uint16_t payload_length){
  (void) ci_field;  //!!! to be remove  //javi
  WMBUS_stl_header_t *stl_header = (WMBUS_stl_header_t*)buffer;
  uint32_t dev_id = wmbus_params.wmbus_device_id;
  uint8_t version = wmbus_params.wmbus_version;

  memset(stl_header, 0, sizeof(WMBUS_stl_header_t));//clear the header
  stl_header->ci_field = ci_field;
  stl_header->access_number = access_number;
  stl_header->conf_word.mode_0_5.mode = mode;
  stl_header->conf_word.mode_0_5.accessibility = accessibility;
  stl_header->conf_word.mode_0_5.synchronized = synchronized;

  if ( mode == 5 ) {	//Security mode 5
#if WMBUS_ENCRYPT
    uint8_t iv[16];
    uint16_t mf = WMBUSframe_Chars2MField(wmbus_params.wmbus_manuf);
    //with long transport layer header, the address from the header should be used
    memcpy(iv, &mf, 2);
    memcpy(iv + 2, &dev_id, 4);
    memcpy(iv + 6, &version, 1);
    memcpy(iv + 7, &wmbus_params.wmbus_device_type, 1);
    memset(iv + 8, access_number, 8);

	stl_header->conf_word.mode_0_5.num_of_enc_blocks = platform_crypto_encrypt(payload, payload, iv, payload_length, 0);

    //printf("The encrypted payload\n"); //javi
    //dump_byte(payload, stl_header->conf_word.mode_0_5.num_of_enc_blocks * 16); //javi

    return 16 * stl_header->conf_word.mode_0_5.num_of_enc_blocks; //payload_length probably changed due to padding
#else

    //dump_byte(payload, payload_length);  //javi

	WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Not support AES yet\n");//javi
	return payload_length;
#endif
  } else {
    return payload_length;
  }
}

typedef enum {
  WMBUS_TPL_HDR_LONG = 0x1,
  WMBUS_TPL_HDR_SHORT = 0x2,
} WMBUS_TPL_header_type_t;

void wmbus_link_decide_tpl_header_type(uint8_t func_code){
    if(wmbus_link_get_role() == WMBUS_METER){
        if(func_code == 0x04){  //C-field:0x44
            wmbus_link_set_tpl_ci_field(WMBUS_CI_EN13757_3_APPLICATION_SHORT);    //0x7A;
        }
        else if((func_code == 0x00) ||(func_code == 0x08)){    //C-field: ACK(0x00), RSP-UD(0x08)
            wmbus_link_set_tpl_ci_field(WMBUS_CI_EN13757_3_TRANSPORT_FROM_METER_SHORT);    //0x8A;           
        }
    }
    else{   //WMBUS_GW
        if(func_code == 0x03){  //C-field:0x43, 0x53
            wmbus_link_set_tpl_ci_field(WMBUS_CI_MBUS_DATA_TO_METER_LONG);    //0x5B;
        }
        else if(func_code == 0x00){     //C-field:0x40
            wmbus_link_set_tpl_ci_field(WMBUS_CI_EN13757_3_TRANSPORT_TO_METER_LONG);    //0x80;           
        }
    }
}

void wmbus_link_derive_key(uint8_t tag, uint32_t mcr, uint32_t ident, uint8_t out_key16[16]){
    uint8_t buf[16] = {0};
    // CMAC( Mk, tag || MCR(4B,L) || Ident(4B,L) || 0x07 padding )  16 bytes
    buf[0] = tag;
    PUT_LE_32(&buf[1], mcr);    //LSB-first
    PUT_LE_32(&buf[5], ident); //LSB-first
    memset(&buf[9], 0x07, 7);
    //printf("tag=%d\n", tag);
    //dump_raw("buf", buf, 16);
    //dump_raw("aesKey", aesKey, 16);
    wise_wmbus_crypto_cmac_gen(wmbus_link_get_encrypt_key(), buf, sizeof(buf), out_key16);
}

void wmbus_link_key_derivation_to_genPKT(void){
    if(wmbus_link_get_role() == WMBUS_METER){   //Meter generates packet to send out
        wmbus_link_derive_key(DC_KENC, wmbus_params.afl.mcr, wmbus_params.wmbus_device_id, Kenc);
        wmbus_link_derive_key(DC_KMAC, wmbus_params.afl.mcr, wmbus_params.wmbus_device_id,Kmac);

        //dump_raw("G-Kenc", Kenc, 16);
        //dump_raw("G-Kmac", Kmac, 16);
    }
    else{   //GW generates packet to send out
        //wmbus_link_derive_key(DC_LENC, wmbus_params.afl.mcr, Rx_DLL_HDR.address.dev_id, Lenc);
        //wmbus_link_derive_key(DC_LMAC, wmbus_params.afl.mcr, Rx_DLL_HDR.address.dev_id, Lmac);
        wmbus_link_derive_key(DC_LENC, wmbus_params.afl.mcr, wmbus_params.tpl.addr.dev_id, Lenc);
        wmbus_link_derive_key(DC_LMAC, wmbus_params.afl.mcr, wmbus_params.tpl.addr.dev_id, Lmac);

        //dump_raw("G-Lenc", Lenc, 16);
        //dump_raw("G-Lmac", Lmac, 16);
    }
}

void wmbus_link_key_derivation_to_parsingPKT(void){
    if(wmbus_link_get_role() == WMBUS_GW){   //Receive packet from Meter
        wmbus_link_derive_key(DC_KENC, Rx_AFL_HDR.mcr, Rx_DLL_HDR.address.dev_id, Kenc);
        wmbus_link_derive_key(DC_KMAC, Rx_AFL_HDR.mcr, Rx_DLL_HDR.address.dev_id, Kmac);

        //dump_raw("P-Kenc", Kenc, 16);
        //dump_raw("P-Kmac", Kmac, 16);
    }
    else{   //Receive packet from GW
        wmbus_link_derive_key(DC_LENC, Rx_AFL_HDR.mcr, Rx_LTL_HDR.ltl_address.id, Lenc);
        wmbus_link_derive_key(DC_LMAC, Rx_AFL_HDR.mcr, Rx_LTL_HDR.ltl_address.id, Lmac);

        //dump_raw("P-Lenc", Lenc, 16);
        //dump_raw("P-Lmac", Lmac, 16);
    }
}

void wmbus_link_create_packet(uint8_t *data_ptr, uint16_t data_len){
    //printf("%s()\n", __func__);//javi

    wmbus_link_decide_tpl_header_type(wmbus_link_get_func_code());

    if((data_ptr == NULL) || (data_len ==0)){
        wmbus_params.tpl.security_mode = 0;
        
        //printf("before set mode 0, wmbus_params.tpl.conf_word.raw=0x%x\n", wmbus_params.tpl.conf_word.raw);//javi
        wmbus_params.tpl.conf_word.mode_0_0.mode = 0;
        //printf("wmbus_params.tpl.conf_word.raw=0x%x\n", wmbus_params.tpl.conf_word.raw);//javi
    }
    else{
        if(wmbus_link_get_role() == WMBUS_GW){   //GW received the STL from Meter
            /* No idea is mode 5 or mode 7 here, so get mode by bit */
            //wmbus_params.tpl.security_mode = (Rx_STL_HDR.conf_word.raw >> 8) & 0x1F;
            wmbus_params.tpl.security_mode = wmbus_whitelist_entry->tx_security_mode;
        }
        else{ //Meter maybe as primary or as secondary to receive the LTL from GW  
            wmbus_params.tpl.security_mode = (Rx_LTL_HDR.conf_word.raw >> 8) & 0x1F;
        }
        
        /* Encryption is required if the payload exists */
        //No matter primary or secondary
        if(wmbus_params.tpl.security_mode == 0){
            wmbus_params.tpl.security_mode = wmbus_params.wmbus_security_mode;
        }

        //printf("wmbus_params.tpl.security_mode=%d\n", wmbus_params.tpl.security_mode);//javi
    }

    //Only STL in silabs, so use TPL-ACC to handshaking for link layer
    /* ELL-ACC, TPL-ACC */
    //Primary handle handshaking in both GW and Meter role 
    //Secondary copy the access number from received packet to send back.
    uint8_t tmp_acc = 0;
    uint8_t tmp_acc_tpl = 0;

    if(wmbus_params.wmbus_primary){
        //GW based on specifif meter to get entry from WL
        //Meter get access number from internal
        tmp_acc = wmbus_link_get_access_number();
        tmp_acc_tpl = wmbus_link_get_access_number_tpl();
    }
    else{
        //TODO: mode 5 ony have TPL-ACC
        //Copy access number from the other side and post to packet
        if(wmbus_link_get_role() == WMBUS_GW){
            //tmp_acc = Rx_STL_HDR.access_number;
            tmp_acc = Rx_ELL_HDR.access_number;
            tmp_acc_tpl = Rx_STL_HDR.access_number;
        }
        else{
            //tmp_acc = Rx_LTL_HDR.access_number;        
            tmp_acc = Rx_ELL_HDR.access_number;
            tmp_acc_tpl = Rx_LTL_HDR.access_number;        
        }
    }

    /* TPL header */
    //uint8_t *tpl = (uint8_t*)malloc(256);
    uint16_t tpl_apl_pos = 0;
    memset(tpl_apl, 0, 512);
    if(wmbus_link_get_role() == WMBUS_METER){
        /* Short TL, CI/ACC/STS/ConfWord */
        tpl_apl[tpl_apl_pos++] = wmbus_params.tpl.ci;

        //printf("STL, ci=0x%x\n", wmbus_params.tpl.ci);//javi

        //tpl[pos++] =wmbus_params.tpl.acc;
        //tpl[pos++] = tmp_acc;
        tpl_apl[tpl_apl_pos++] = tmp_acc_tpl;
        tpl_apl[tpl_apl_pos++] = wmbus_params.tpl.sts;

        PUT_LE_16(&tpl_apl[tpl_apl_pos], wmbus_params.tpl.conf_word.raw);
        tpl_apl_pos +=2;

        if(wmbus_params.tpl.security_mode == 7 ){
            tpl_apl[tpl_apl_pos++] = wmbus_params.tpl.conf_ext.raw;
        }

        memcpy(&Tx_STL_HDR, tpl_apl, tpl_apl_pos);
        //dump_raw("Tx_STL_HDR", &Tx_STL_HDR, pos);    //javi
    }
    else{   //GW
        /* Long TL header */
        tpl_apl[tpl_apl_pos++] = wmbus_params.tpl.ci;

        //printf("LTL, ci=0x%x\n", wmbus_params.tpl.ci);//javi

        /* Ident (4B, LSB-first) */
        //GW fill in the address of Meter from the received packet
        /* Identification (4 bytes, LSB first) */
        PUT_LE_32(&tpl_apl[tpl_apl_pos], wmbus_params.tpl.addr.dev_id);
        tpl_apl_pos +=4;

        /* Manufacturer (2B, LSB-first) */
        PUT_LE_16(&tpl_apl[tpl_apl_pos], wmbus_params.tpl.addr.manuf);
        tpl_apl_pos +=2;

        /* Version + Device type */
        tpl_apl[tpl_apl_pos++] = wmbus_params.tpl.addr.version;
        tpl_apl[tpl_apl_pos++] = wmbus_params.tpl.addr.dev_type;
        /* ACC + STS */
        //tpl[pos++] = wmbus_params.tpl.acc;
        //tpl[pos++] = tmp_acc;
        tpl_apl[tpl_apl_pos++] = tmp_acc_tpl;
        tpl_apl[tpl_apl_pos++] = wmbus_params.tpl.sts;

        /* Conf. field (LSB-first) */
        PUT_LE_16(&tpl_apl[tpl_apl_pos], wmbus_params.tpl.conf_word.raw);
        tpl_apl_pos +=2;

        if(wmbus_params.tpl.security_mode == 7 ){
            /* Config field extension */
            tpl_apl[tpl_apl_pos++] = wmbus_params.tpl.conf_ext.raw;
        }

        memcpy(&Tx_LTL_HDR, tpl_apl, tpl_apl_pos);
        //dump_raw("Tx_LTL_HDR", &Tx_LTL_HDR, pos);    //javi
    }

    //
    uint8_t afl_fixed[AFL_ALL_SIZE]; // CI, AFLL, FCL(2), MCL(1), MCR(4), ML(2)
    uint8_t afl_fixed_len = 0;
    
    /*
    //mode 0 includes two case:
    //1. There is payload
    //2. mode 5/7 but there is no payload
    */
    if(wmbus_params.tpl.security_mode == 0){
        memcpy(&tpl_apl[tpl_apl_pos], data_ptr, data_len);
        tpl_apl_pos += data_len;
    }
    else{
        uint8_t blocks = (data_len + 2 + 15) / 16;
        uint16_t enc_len = 0;

        enc_plain = &tpl_apl[tpl_apl_pos];
        memset(enc_plain, 0, blocks*16);

        enc_plain[enc_len++] = 0x2F;
        enc_plain[enc_len++] = 0x2F;

        memcpy(enc_plain + enc_len, data_ptr, data_len);
        enc_len += data_len;

        /* padding: 0x2F */
        /* Mode 7 has option to support TPL-padding */
        while (enc_len % 16 != 0) {
            enc_plain[enc_len++] = 0x2F;
        }

        //dump_raw("TPL plaintext", enc_plain, enc_len);

        //Fill in TPL header
        if(wmbus_params.tpl.security_mode == 5){
            wmbus_params.tpl.conf_word.mode_0_5.accessibility = wmbus_link_get_accessibility();
            wmbus_params.tpl.conf_word.mode_0_5.synchronized = 0;
            wmbus_params.tpl.conf_word.mode_0_5.mode = 5;
            wmbus_params.tpl.conf_word.mode_0_5.num_of_enc_blocks = blocks;
        }
        else if(wmbus_params.tpl.security_mode == 7){
            wmbus_params.tpl.conf_word.mode_0_7.content_message = 0;
            wmbus_params.tpl.conf_word.mode_0_7.counter_size = 0;
            wmbus_params.tpl.conf_word.mode_0_7.sec_mode = 7;
            wmbus_params.tpl.conf_word.mode_0_7.enc_blocks_16B = blocks;
            wmbus_params.tpl.conf_word.mode_0_7.tpl_padding = 0;
            wmbus_params.tpl.conf_word.mode_0_7.content_index = 0;
        }
        /* update conf_word */
        if(wmbus_link_get_role() == WMBUS_METER){    //STL
            //tpl[3] = (uint8_t)(wmbus_params.tpl.conf_word.raw & 0xFF);
            //tpl[4] = (uint8_t)(wmbus_params.tpl.conf_word.raw >> 8);    
            PUT_LE_16(&tpl_apl[3], wmbus_params.tpl.conf_word.raw);
        }
        else{   //GW LTL
            //tpl[11] = (uint8_t)(wmbus_params.tpl.conf_word.raw & 0xFF);
            //tpl[12] = (uint8_t)(wmbus_params.tpl.conf_word.raw >> 8);
            PUT_LE_16(&tpl_apl[11], wmbus_params.tpl.conf_word.raw);
        }

        /* Separate mode 5/7 here*/
        if(wmbus_params.tpl.security_mode == 5){
            uint8_t iv[16];
            if(wmbus_link_get_role() == WMBUS_METER){
                // Manufacturer (2 bytes, LSB first)
                PUT_LE_16(&iv[14], WMBUSframe_Chars2MField(wmbus_params.wmbus_manuf));

                // Identification (4 bytes, LSB first)
                PUT_LE_32(&iv[10], wmbus_params.wmbus_device_id);

                // Version / DevType
                iv[9] = wmbus_params.wmbus_version;
                iv[8] = wmbus_params.wmbus_device_type;
            }
            else{
                // Manufacturer (2 bytes, LSB first)
                PUT_LE_16(&iv[14], Rx_DLL_HDR.address.manuf);

                // Identification (4 bytes, LSB first)
                PUT_LE_32(&iv[10], Rx_DLL_HDR.address.dev_id);

                // Version / DevType
                iv[9] = Rx_DLL_HDR.address.version;
                iv[8] = Rx_DLL_HDR.address.dev_type;
            }

            // Access Number repeated 8 times
            for (int i = 0; i < 8; i++){
                //iv[i] = tmp_acc;
                iv[i] = tmp_acc_tpl;
            }

            //dump_raw("mode 5 iv", iv, 16);  //javi
            int ret=0;
            if ((ret = wise_wmbus_aes128_cbc_encrypt(wmbus_link_get_encrypt_key(), iv, enc_plain, enc_len, enc_plain)) != 0){
                debug_print("tp1\n");
                return ret;
            }

            //dump_raw("mode 5 TPL enc-ct", enc_ct, enc_len); //javi
            tpl_apl_pos += enc_len;
            //dump_raw("mode 5 TPL all", tpl, pos);
        }
        else if(wmbus_params.tpl.security_mode == 7){
            uint8_t iv_zero[16] = {0};
            int ret=0;

            wmbus_link_key_derivation_to_genPKT();

            if(wmbus_link_get_role() == WMBUS_METER){   //Meter generates packet to send out
                if ((ret = wise_wmbus_aes128_cbc_encrypt(Kenc, iv_zero, enc_plain, enc_len, enc_plain)) != 0)
                {
                    debug_print("tp2\n");
                    return ret;
                }
            }
            else{
                if ((ret = wise_wmbus_aes128_cbc_encrypt(Lenc, iv_zero, enc_plain, enc_len, enc_plain)) != 0)
                {
                    debug_print("tp3\n");
                    return ret;
                }
            }
            //dump_raw("TPL enc-ct", enc_ct, enc_len);
            tpl_apl_pos += enc_len;
            //dump_raw("TPL all", tpl, pos);

            /* Prepare AFL content */
            // CI, AFLL, FCL(2), MCL(1), MCR(4), ML(2)
            afl_fixed[afl_fixed_len++] = wmbus_params.afl.ci;
            afl_fixed[afl_fixed_len++] = 0x00; // AFLL reserved as 0,  will fill in it later

            PUT_LE_16(&afl_fixed[afl_fixed_len], wmbus_params.afl.fcl.raw);
            afl_fixed_len += 2;

            if(wmbus_params.afl.fcl.detailed.mclp == 1){
                afl_fixed[afl_fixed_len++] = wmbus_params.afl.mcl.raw;
            }
            if(wmbus_params.afl.fcl.detailed.kip ==1){
                PUT_LE_16(&afl_fixed[afl_fixed_len], wmbus_params.afl.ki.raw);
                afl_fixed_len += 2;
            }
            if(wmbus_params.afl.fcl.detailed.mcrp == 1){
                PUT_LE_32(&afl_fixed[afl_fixed_len], wmbus_params.afl.mcr);
                afl_fixed_len += 4;
            }
            
            wmbus_params.afl.mac_len = wmbus_at_to_taglen(wmbus_params.afl.mcl.detailed.at); // mode 7 turncutes 8Bytes
            
            // AFLL = (FCL+MCL+MCR + MAC legth + ML)
            if(wmbus_params.afl.fcl.detailed.mlp ==1){
                afl_fixed[1] = afl_fixed_len - 2 + wmbus_params.afl.mac_len + AFL_ML_SIZE;
            }
            else{
               afl_fixed[1] = afl_fixed_len - 2 + wmbus_params.afl.mac_len;
            }
            
            //dump_raw("AFL(fixed)", afl_fixed, afl_fixed_len);   //javi
            
            // calculate MAC-16
            //protect message: MCL/KI/MCR/ML(presence of AFL.MCL field) and the CT of TPL
            //uint8_t *mac_in = (uint8_t*)malloc(256);
            uint8_t mac16[16];
            memset(mac16, 0, 16);
            memset(mac_in, 0, 512);
            uint16_t mac_in_len = 0;

            if(wmbus_params.afl.fcl.detailed.mclp == 1){
               mac_in[mac_in_len++] = wmbus_params.afl.mcl.raw;
            }
            if(wmbus_params.afl.fcl.detailed.kip ==1){
                PUT_LE_16(&mac_in[mac_in_len], wmbus_params.afl.ki.raw);
                mac_in_len += 2;
            }
            if(wmbus_params.afl.fcl.detailed.mcrp == 1){
                PUT_LE_32(&mac_in[mac_in_len], wmbus_params.afl.mcr);
                mac_in_len += 4;
            }
            if(wmbus_params.afl.fcl.detailed.mlp ==1){
                PUT_LE_16(&mac_in[mac_in_len], wmbus_params.afl.ml);
                mac_in_len += 2;
            }
            
            memcpy(mac_in + mac_in_len, tpl_apl, tpl_apl_pos);
            mac_in_len += tpl_apl_pos;
            //dump_raw("mac_in", mac_in, mac_in_len); //javi
            
            if(wmbus_link_get_role() == WMBUS_METER){   //Meter generates packet to send out{
                wise_wmbus_crypto_cmac_gen(Kmac, mac_in, mac_in_len, mac16);
            }
            else{
                wise_wmbus_crypto_cmac_gen(Lmac, mac_in, mac_in_len, mac16);
            }

            //free(mac_in);

            //dump_raw("MAC-16", mac16, 16);    //javi
            // truncate 8Bytes MAC into AFL(Mode-7)
            //memcpy(wmbus_params.afl.mac, mac16, wmbus_params.afl.mac_len);
            memcpy(&afl_fixed[afl_fixed_len], mac16, wmbus_params.afl.mac_len);
            afl_fixed_len += wmbus_params.afl.mac_len;
            
            if(wmbus_params.afl.fcl.detailed.mlp ==1){
                wmbus_params.afl.ml = (uint16_t)enc_len;

                PUT_LE_16(&afl_fixed[afl_fixed_len], wmbus_params.afl.ml);
                afl_fixed_len += 2;
            }
        }//mode 7
    }

#ifdef WMBUS_GW_PREENCRYPTION
    uint8_t *tmp_buf = NULL;
    uint16_t *tmp_length_p = NULL;
    if((wmbus_link_get_role() == WMBUS_GW) && (data_len!=0)){
        memset(connection_p->tx_in_flight_buffer, 0, wmbus_max_buffer_len);
        connection_p->tx_in_flight_length = 10; //Reserved 10 bytes for DLL header

        tmp_buf = connection_p->tx_in_flight_buffer;
        tmp_length_p = &connection_p->tx_in_flight_length ;
        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Pre gen packet set to connection_p->tx_in_flight_buffer=0x%x\n", tmp_buf);    //javi.dbg
    }
    else{
        memset(tx_buffer, 0, TX_FIFO_SIZE);
        tx_length = 10; //Reserved 10 bytes for DLL header
        tmp_buf = tx_buffer;
        tmp_length_p = &tx_length; 
        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Gen packet set to tx_buffer=0x%x for RF Tx to send directly\n", tmp_buf);    //javi.dbg
    }
//javi. replaced by above
//        memset(connection_p->tx_in_flight_buffer, 0, wmbus_max_buffer_len);
//        connection_p->tx_in_flight_length = 10; //Reserved 10 bytes for DLL header
    
        //mode 5 does not have ELL header
        if(wmbus_params.tpl.security_mode != 5){
            //ell
            WMBUS_ell_short_header_t ell[sizeof(WMBUS_ell_short_header_t)] = {0};
            Tx_ELL_HDR.ci_field = wmbus_params.ell.ci_field;
            Tx_ELL_HDR.comm_control.raw = wmbus_params.ell.comm_control.raw;
            //Tx_ELL_HDR.access_number = wmbus_params.ell.access_number;    //javi. For testing
            Tx_ELL_HDR.access_number = tmp_acc;
            
            memcpy(&tmp_buf[*tmp_length_p], (uint8_t *)(&Tx_ELL_HDR), sizeof(WMBUS_ell_short_header_t));
            *tmp_length_p += sizeof(WMBUS_ell_short_header_t);
    
            //dump_raw("Tx_ELL_HDR", &Tx_ELL_HDR, sizeof(WMBUS_ell_short_header_t));    //javi
        }
    
        if((data_ptr != NULL) && (data_len !=0) && (wmbus_params.tpl.security_mode == 7)){
            //afl
            memcpy(&tmp_buf[*tmp_length_p], afl_fixed, afl_fixed_len);
            *tmp_length_p += afl_fixed_len;
        }
        
        //tpl
        memcpy(&tmp_buf[*tmp_length_p], tpl_apl, tpl_apl_pos);
        *tmp_length_p += tpl_apl_pos;
        //free(tpl);
    
        //printf("tx_length=%d, %d, %d, %d,\n", tx_length, sizeof(WMBUS_ell_short_header_t), afl_fixed_len, pos); //javi
    
        /* Process DLL */
        Tx_DLL_HDR.len_field = (uint8_t)(*tmp_length_p -1);   //Len does not include itself
    
        Tx_DLL_HDR.c_field.detailed.primary = wmbus_params.wmbus_primary;
        if(wmbus_params.wmbus_primary){
            Tx_DLL_HDR.c_field.detailed.fcv_dfc = wmbus_params.wmbus_FCV;
            if(wmbus_params.wmbus_FCV){
                Tx_DLL_HDR.c_field.detailed.fcb_acd = wmbus_params.wmbus_FCB;
            }else{
                Tx_DLL_HDR.c_field.detailed.fcb_acd = 0;
            }
        }else{
            Tx_DLL_HDR.c_field.detailed.fcv_dfc = wmbus_params.wmbus_DFC;
            Tx_DLL_HDR.c_field.detailed.fcb_acd = wmbus_params.wmbus_ACD;
        }
        Tx_DLL_HDR.c_field.detailed.function_code = wmbus_link_get_func_code();
    
        PUT_LE_16(&(Tx_DLL_HDR.address.manuf ), WMBUSframe_Chars2MField(wmbus_params.wmbus_manuf));
        PUT_LE_32(&(Tx_DLL_HDR.address.dev_id), wmbus_params.wmbus_device_id);
    
        Tx_DLL_HDR.address.version = wmbus_params.wmbus_version;
        Tx_DLL_HDR.address.dev_type = wmbus_params.wmbus_device_type;
        
        memcpy(tmp_buf, &Tx_DLL_HDR, sizeof(WMBUS_dll_header_t));
        //dump_raw("create PKT no CRC", tmp_buf, *tmp_length_p); //javi.dbg
        WMBUS_DBG_DUMP_MSG_PRINTF(WMBUS_DBG_MSG_DEBUG, "create PKT no CRC", tmp_buf, *tmp_length_p); //javi.dbg
#else
    memset(tx_buffer, 0, TX_FIFO_SIZE);
    tx_length = 10; //Reserved 10 bytes for DLL header

    //mode 5 does not have ELL header
    if(wmbus_params.tpl.security_mode != 5){
        //ell
        WMBUS_ell_short_header_t ell[sizeof(WMBUS_ell_short_header_t)] = {0};
        Tx_ELL_HDR.ci_field = wmbus_params.ell.ci_field;
        Tx_ELL_HDR.comm_control.raw = wmbus_params.ell.comm_control.raw;
        //Tx_ELL_HDR.access_number = wmbus_params.ell.access_number;    //javi. For testing
        Tx_ELL_HDR.access_number = tmp_acc;
        
        memcpy(&tx_buffer[tx_length], (uint8_t *)(&Tx_ELL_HDR), sizeof(WMBUS_ell_short_header_t));
        tx_length += sizeof(WMBUS_ell_short_header_t);

        //dump_raw("Tx_ELL_HDR", &Tx_ELL_HDR, sizeof(WMBUS_ell_short_header_t));    //javi
    }

    if((data_ptr != NULL) && (data_len !=0) && (wmbus_params.tpl.security_mode == 7)){
        //afl
        memcpy(&tx_buffer[tx_length], afl_fixed, afl_fixed_len);
        tx_length += afl_fixed_len;
    }
    
    //tpl
    memcpy(&tx_buffer[tx_length], tpl_apl, tpl_apl_pos);
    tx_length += tpl_apl_pos;
    //free(tpl);

    //printf("tx_length=%d, %d, %d, %d,\n", tx_length, sizeof(WMBUS_ell_short_header_t), afl_fixed_len, pos); //javi

    /* Process DLL */
    Tx_DLL_HDR.len_field = (uint8_t)(tx_length -1);   //Len does not include itself

    Tx_DLL_HDR.c_field.detailed.primary = wmbus_params.wmbus_primary;
    if(wmbus_params.wmbus_primary){
        Tx_DLL_HDR.c_field.detailed.fcv_dfc = wmbus_params.wmbus_FCV;
        if(wmbus_params.wmbus_FCV){
            Tx_DLL_HDR.c_field.detailed.fcb_acd = wmbus_params.wmbus_FCB;
        }else{
            Tx_DLL_HDR.c_field.detailed.fcb_acd = 0;
        }
    }else{
        Tx_DLL_HDR.c_field.detailed.fcv_dfc = wmbus_params.wmbus_DFC;
        Tx_DLL_HDR.c_field.detailed.fcb_acd = wmbus_params.wmbus_ACD;
    }
    Tx_DLL_HDR.c_field.detailed.function_code = wmbus_link_get_func_code();

    PUT_LE_16(&(Tx_DLL_HDR.address.manuf ), WMBUSframe_Chars2MField(wmbus_params.wmbus_manuf));
    PUT_LE_32(&(Tx_DLL_HDR.address.dev_id), wmbus_params.wmbus_device_id);

    Tx_DLL_HDR.address.version = wmbus_params.wmbus_version;
    Tx_DLL_HDR.address.dev_type = wmbus_params.wmbus_device_type;
    
    memcpy(tx_buffer, &Tx_DLL_HDR, sizeof(WMBUS_dll_header_t));
//    dump_raw("tx_buffer no CRC", tx_buffer, tx_length); //javi.dbg
#endif
}

#ifdef WMBUS_GW_PREENCRYPTION

/* Note: Access number must take care !!!! */
void wmbus_link_create_packet_next(uint8_t *data_ptr, uint16_t data_len){
    //printf("%s()\n", __func__);//javi
    if((data_ptr == NULL) || (data_len ==0)){
        wmbus_params.tpl.security_mode = 0;
        
        //printf("before set mode 0, wmbus_params.tpl.conf_word.raw=0x%x\n", wmbus_params.tpl.conf_word.raw);//javi
        wmbus_params.tpl.conf_word.mode_0_0.mode = 0;
        //printf("wmbus_params.tpl.conf_word.raw=0x%x\n", wmbus_params.tpl.conf_word.raw);//javi
        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "%s() generate NULL pakcet\n", __func__);    //javi
    }
    else{
        if(wmbus_link_get_role() == WMBUS_GW){   //GW received the STL from Meter
            /* No idea is mode 5 or mode 7 here, so get mode by bit */
            //wmbus_params.tpl.security_mode = (Rx_STL_HDR.conf_word.raw >> 8) & 0x1F;
            wmbus_params.tpl.security_mode = wmbus_whitelist_entry->tx_security_mode;
        }
        else{ //Meter maybe as primary or as secondary to receive the LTL from GW  
            wmbus_params.tpl.security_mode = (Rx_LTL_HDR.conf_word.raw >> 8) & 0x1F;
        }
        
        /* Encryption is required if the payload exists */
        //No matter primary or secondary
        if(wmbus_params.tpl.security_mode == 0){
            wmbus_params.tpl.security_mode = wmbus_params.wmbus_security_mode;
        }

        //printf("wmbus_params.tpl.security_mode=%d\n", wmbus_params.tpl.security_mode);//javi
    }

    //Only STL in silabs, so use TPL-ACC to handshaking for link layer
    /* ELL-ACC, TPL-ACC */
    //Primary handle handshaking in both GW and Meter role 
    //Secondary copy the access number from received packet to send back.
    uint8_t tmp_acc = 0;
    uint8_t tmp_acc_tpl = 0;
    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "check wmbus_params.wmbus_primary=%d\n", wmbus_params.wmbus_primary);    //javi

    if(wmbus_params.wmbus_primary){
        //GW based on specifif meter to get entry from WL
        //Meter get access number from internal
        tmp_acc = wmbus_link_get_access_number() + 1;
        tmp_acc_tpl = wmbus_link_get_access_number_tpl() + 1;
        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "next acc=0x%x, next acc_tpl=0x%x\n", tmp_acc, tmp_acc_tpl);    //javi
    }
    else{
        //TODO: mode 5 ony have TPL-ACC
        //Copy access number from the other side and post to packet
        if(wmbus_link_get_role() == WMBUS_GW){
            //tmp_acc = Rx_ELL_HDR.access_number + 1;
            //tmp_acc_tpl = Rx_STL_HDR.access_number + 1;
            //WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Rx_ELL_HD.Racc=0x%x, tmp_acc=0x%x\n", Rx_ELL_HDR.access_number, tmp_acc);    //javi
            tmp_acc = wmbus_link_get_access_number() + 1;
            tmp_acc_tpl = wmbus_link_get_access_number_tpl() + 1;
            WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "next acc=0x%x, next acc_tpl=0x%x\n", tmp_acc, tmp_acc_tpl);    //javi
        }
        else{
            //tmp_acc = Rx_LTL_HDR.access_number;        
            tmp_acc = Rx_ELL_HDR.access_number;
            tmp_acc_tpl = Rx_LTL_HDR.access_number;        
        }
    }

    /* TPL header */
    //uint8_t *tpl = (uint8_t*)malloc(256);
    uint16_t tpl_apl_pos = 0;
    memset(tpl_apl, 0, 512);
    if(wmbus_link_get_role() == WMBUS_METER){
        /* Short TL, CI/ACC/STS/ConfWord */
        tpl_apl[tpl_apl_pos++] = wmbus_params.tpl.ci;

        //printf("STL, ci=0x%x\n", wmbus_params.tpl.ci);//javi

        //tpl[pos++] =wmbus_params.tpl.acc;
        //tpl[pos++] = tmp_acc;
        tpl_apl[tpl_apl_pos++] = tmp_acc_tpl;
        tpl_apl[tpl_apl_pos++] = wmbus_params.tpl.sts;

        PUT_LE_16(&tpl_apl[tpl_apl_pos], wmbus_params.tpl.conf_word.raw);
        tpl_apl_pos +=2;

        if(wmbus_params.tpl.security_mode == 7 ){
            tpl_apl[tpl_apl_pos++] = wmbus_params.tpl.conf_ext.raw;
        }

        memcpy(&Tx_STL_HDR, tpl_apl, tpl_apl_pos);
        //dump_raw("Tx_STL_HDR", &Tx_STL_HDR, pos);    //javi
    }
    else{   //GW
        /* Long TL header */
        tpl_apl[tpl_apl_pos++] = wmbus_params.tpl.ci;

        //printf("LTL, ci=0x%x\n", wmbus_params.tpl.ci);//javi

        /* Ident (4B, LSB-first) */
        //GW fill in the address of Meter from the received packet
        /* Identification (4 bytes, LSB first) */
        PUT_LE_32(&tpl_apl[tpl_apl_pos], wmbus_params.tpl.addr.dev_id);
        tpl_apl_pos +=4;

        /* Manufacturer (2B, LSB-first) */
        PUT_LE_16(&tpl_apl[tpl_apl_pos], wmbus_params.tpl.addr.manuf);
        tpl_apl_pos +=2;

        /* Version + Device type */
        tpl_apl[tpl_apl_pos++] = wmbus_params.tpl.addr.version;
        tpl_apl[tpl_apl_pos++] = wmbus_params.tpl.addr.dev_type;
        /* ACC + STS */
        //tpl[pos++] = wmbus_params.tpl.acc;
        //tpl[pos++] = tmp_acc;
        tpl_apl[tpl_apl_pos++] = tmp_acc_tpl;
        tpl_apl[tpl_apl_pos++] = wmbus_params.tpl.sts;

        /* Conf. field (LSB-first) */
        PUT_LE_16(&tpl_apl[tpl_apl_pos], wmbus_params.tpl.conf_word.raw);
        tpl_apl_pos +=2;

        if(wmbus_params.tpl.security_mode == 7 ){
            /* Config field extension */
            tpl_apl[tpl_apl_pos++] = wmbus_params.tpl.conf_ext.raw;
        }

        memcpy(&Tx_LTL_HDR, tpl_apl, tpl_apl_pos);
        //dump_raw("Tx_LTL_HDR", &Tx_LTL_HDR, pos);    //javi
    }

    //
    uint8_t afl_fixed[AFL_ALL_SIZE]; // CI, AFLL, FCL(2), MCL(1), MCR(4), ML(2)
    uint8_t afl_fixed_len = 0;
    
    /*
    //mode 0 includes two case:
    //1. There is payload
    //2. mode 5/7 but there is no payload
    */
    if(wmbus_params.tpl.security_mode == 0){
        memcpy(&tpl_apl[tpl_apl_pos], data_ptr, data_len);
        tpl_apl_pos += data_len;
    }
    else{
        uint8_t blocks = (data_len + 2 + 15) / 16;
        uint16_t enc_len = 0;

        enc_plain = &tpl_apl[tpl_apl_pos];
        memset(enc_plain, 0, blocks*16);

        enc_plain[enc_len++] = 0x2F;
        enc_plain[enc_len++] = 0x2F;

        memcpy(enc_plain + enc_len, data_ptr, data_len);
        enc_len += data_len;

        /* padding: 0x2F */
        /* Mode 7 has option to support TPL-padding */
        while (enc_len % 16 != 0) {
            enc_plain[enc_len++] = 0x2F;
        }

        //dump_raw("TPL plaintext", enc_plain, enc_len);

        //Fill in TPL header
        if(wmbus_params.tpl.security_mode == 5){
            wmbus_params.tpl.conf_word.mode_0_5.accessibility = wmbus_link_get_accessibility();
            wmbus_params.tpl.conf_word.mode_0_5.synchronized = 0;
            wmbus_params.tpl.conf_word.mode_0_5.mode = 5;
            wmbus_params.tpl.conf_word.mode_0_5.num_of_enc_blocks = blocks;
        }
        else if(wmbus_params.tpl.security_mode == 7){
            wmbus_params.tpl.conf_word.mode_0_7.content_message = 0;
            wmbus_params.tpl.conf_word.mode_0_7.counter_size = 0;
            wmbus_params.tpl.conf_word.mode_0_7.sec_mode = 7;
            wmbus_params.tpl.conf_word.mode_0_7.enc_blocks_16B = blocks;
            wmbus_params.tpl.conf_word.mode_0_7.tpl_padding = 0;
            wmbus_params.tpl.conf_word.mode_0_7.content_index = 0;
        }
        /* update conf_word */
        if(wmbus_link_get_role() == WMBUS_METER){    //STL
            //tpl[3] = (uint8_t)(wmbus_params.tpl.conf_word.raw & 0xFF);
            //tpl[4] = (uint8_t)(wmbus_params.tpl.conf_word.raw >> 8);    
            PUT_LE_16(&tpl_apl[3], wmbus_params.tpl.conf_word.raw);
        }
        else{   //GW LTL
            //tpl[11] = (uint8_t)(wmbus_params.tpl.conf_word.raw & 0xFF);
            //tpl[12] = (uint8_t)(wmbus_params.tpl.conf_word.raw >> 8);
            PUT_LE_16(&tpl_apl[11], wmbus_params.tpl.conf_word.raw);
        }

        /* Separate mode 5/7 here*/
        if(wmbus_params.tpl.security_mode == 5){
            uint8_t iv[16];
            if(wmbus_link_get_role() == WMBUS_METER){
                // Manufacturer (2 bytes, LSB first)
                PUT_LE_16(&iv[14], WMBUSframe_Chars2MField(wmbus_params.wmbus_manuf));

                // Identification (4 bytes, LSB first)
                PUT_LE_32(&iv[10], wmbus_params.wmbus_device_id);

                // Version / DevType
                iv[9] = wmbus_params.wmbus_version;
                iv[8] = wmbus_params.wmbus_device_type;
            }
            else{
                // Manufacturer (2 bytes, LSB first)
                PUT_LE_16(&iv[14], Rx_DLL_HDR.address.manuf);

                // Identification (4 bytes, LSB first)
                PUT_LE_32(&iv[10], Rx_DLL_HDR.address.dev_id);

                // Version / DevType
                iv[9] = Rx_DLL_HDR.address.version;
                iv[8] = Rx_DLL_HDR.address.dev_type;
            }

            // Access Number repeated 8 times
            for (int i = 0; i < 8; i++){
                //iv[i] = tmp_acc;
                iv[i] = tmp_acc_tpl;
            }

            //dump_raw("mode 5 iv", iv, 16);  //javi
            int ret=0;
            if ((ret = wise_wmbus_aes128_cbc_encrypt(wmbus_link_get_encrypt_key(), iv, enc_plain, enc_len, enc_plain)) != 0){
                debug_print("tp1\n");
                return ret;
            }

            //dump_raw("mode 5 TPL enc-ct", enc_ct, enc_len); //javi
            tpl_apl_pos += enc_len;
            //dump_raw("mode 5 TPL all", tpl, pos);
        }
        else if(wmbus_params.tpl.security_mode == 7){
            uint8_t iv_zero[16] = {0};
            int ret=0;

            wmbus_link_key_derivation_to_genPKT();

            if(wmbus_link_get_role() == WMBUS_METER){   //Meter generates packet to send out
                if ((ret = wise_wmbus_aes128_cbc_encrypt(Kenc, iv_zero, enc_plain, enc_len, enc_plain)) != 0)
                {
                    debug_print("tp2\n");
                    return ret;
                }
            }
            else{
                if ((ret = wise_wmbus_aes128_cbc_encrypt(Lenc, iv_zero, enc_plain, enc_len, enc_plain)) != 0)
                {
                    debug_print("tp3\n");
                    return ret;
                }
            }
            //dump_raw("TPL enc-ct", enc_ct, enc_len);
            tpl_apl_pos += enc_len;
            //dump_raw("TPL all", tpl, pos);

            /* Prepare AFL content */
            // CI, AFLL, FCL(2), MCL(1), MCR(4), ML(2)
            afl_fixed[afl_fixed_len++] = wmbus_params.afl.ci;
            afl_fixed[afl_fixed_len++] = 0x00; // AFLL reserved as 0,  will fill in it later

            PUT_LE_16(&afl_fixed[afl_fixed_len], wmbus_params.afl.fcl.raw);
            afl_fixed_len += 2;

            if(wmbus_params.afl.fcl.detailed.mclp == 1){
                afl_fixed[afl_fixed_len++] = wmbus_params.afl.mcl.raw;
            }
            if(wmbus_params.afl.fcl.detailed.kip ==1){
                PUT_LE_16(&afl_fixed[afl_fixed_len], wmbus_params.afl.ki.raw);
                afl_fixed_len += 2;
            }
            if(wmbus_params.afl.fcl.detailed.mcrp == 1){
                PUT_LE_32(&afl_fixed[afl_fixed_len], wmbus_params.afl.mcr);
                afl_fixed_len += 4;
            }
            
            wmbus_params.afl.mac_len = wmbus_at_to_taglen(wmbus_params.afl.mcl.detailed.at); // mode 7 turncutes 8Bytes
            
            // AFLL = (FCL+MCL+MCR + MAC legth + ML)
            if(wmbus_params.afl.fcl.detailed.mlp ==1){
                afl_fixed[1] = afl_fixed_len - 2 + wmbus_params.afl.mac_len + AFL_ML_SIZE;
            }
            else{
               afl_fixed[1] = afl_fixed_len - 2 + wmbus_params.afl.mac_len;
            }
            
            //dump_raw("AFL(fixed)", afl_fixed, afl_fixed_len);   //javi
            
            // calculate MAC-16
            //protect message: MCL/KI/MCR/ML(presence of AFL.MCL field) and the CT of TPL
            //uint8_t *mac_in = (uint8_t*)malloc(256);
            uint8_t mac16[16];
            memset(mac16, 0, 16);
            memset(mac_in, 0, 512);
            uint16_t mac_in_len = 0;

            if(wmbus_params.afl.fcl.detailed.mclp == 1){
               mac_in[mac_in_len++] = wmbus_params.afl.mcl.raw;
            }
            if(wmbus_params.afl.fcl.detailed.kip ==1){
                PUT_LE_16(&mac_in[mac_in_len], wmbus_params.afl.ki.raw);
                mac_in_len += 2;
            }
            if(wmbus_params.afl.fcl.detailed.mcrp == 1){
                PUT_LE_32(&mac_in[mac_in_len], wmbus_params.afl.mcr);
                mac_in_len += 4;
            }
            if(wmbus_params.afl.fcl.detailed.mlp ==1){
                PUT_LE_16(&mac_in[mac_in_len], wmbus_params.afl.ml);
                mac_in_len += 2;
            }
            
            memcpy(mac_in + mac_in_len, tpl_apl, tpl_apl_pos);
            mac_in_len += tpl_apl_pos;
            //dump_raw("mac_in", mac_in, mac_in_len); //javi
            
            if(wmbus_link_get_role() == WMBUS_METER){   //Meter generates packet to send out{
                wise_wmbus_crypto_cmac_gen(Kmac, mac_in, mac_in_len, mac16);
            }
            else{
                wise_wmbus_crypto_cmac_gen(Lmac, mac_in, mac_in_len, mac16);
            }

            //free(mac_in);

            //dump_raw("MAC-16", mac16, 16);    //javi
            // truncate 8Bytes MAC into AFL(Mode-7)
            //memcpy(wmbus_params.afl.mac, mac16, wmbus_params.afl.mac_len);
            memcpy(&afl_fixed[afl_fixed_len], mac16, wmbus_params.afl.mac_len);
            afl_fixed_len += wmbus_params.afl.mac_len;
            
            if(wmbus_params.afl.fcl.detailed.mlp ==1){
                wmbus_params.afl.ml = (uint16_t)enc_len;

                PUT_LE_16(&afl_fixed[afl_fixed_len], wmbus_params.afl.ml);
                afl_fixed_len += 2;
            }
        }//mode 7
    }

    uint8_t *tmp_buf = NULL;
    uint16_t *tmp_length_p = NULL;
    if((wmbus_link_get_role() == WMBUS_GW) && (data_len!=0)){
        memset(connection_p->tx_in_flight_buffer, 0, wmbus_max_buffer_len);
        connection_p->tx_in_flight_length = 10; //Reserved 10 bytes for DLL header

        tmp_buf = connection_p->tx_in_flight_buffer;
        tmp_length_p = &connection_p->tx_in_flight_length ;
        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "NEXT packet set to connection_p->tx_in_flight_buffer=0x%x\n", tmp_buf);    //javi.dbg
    }
    else{
        memset(tx_buffer, 0, TX_FIFO_SIZE);
        tx_length = 10; //Reserved 10 bytes for DLL header
        tmp_buf = tx_buffer;
        tmp_length_p = &tx_length; 
        //Pre-encryption had generate empty packet in tx_buffer to be send out directly
        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "NEXT NULL packet next in tx_buffer=0x%x for RF Tx directly in the future\n", tmp_buf);
    }
//javi. replaced by above
//        memset(connection_p->tx_in_flight_buffer, 0, wmbus_max_buffer_len);
//        connection_p->tx_in_flight_length = 10; //Reserved 10 bytes for DLL header
    
        //mode 5 does not have ELL header
        if(wmbus_params.tpl.security_mode != 5){
            //ell
            WMBUS_ell_short_header_t ell[sizeof(WMBUS_ell_short_header_t)] = {0};
            Tx_ELL_HDR.ci_field = wmbus_params.ell.ci_field;
            Tx_ELL_HDR.comm_control.raw = wmbus_params.ell.comm_control.raw;
            //Tx_ELL_HDR.access_number = wmbus_params.ell.access_number;    //javi. For testing
            Tx_ELL_HDR.access_number = tmp_acc;
            
            memcpy(&tmp_buf[*tmp_length_p], (uint8_t *)(&Tx_ELL_HDR), sizeof(WMBUS_ell_short_header_t));
            *tmp_length_p += sizeof(WMBUS_ell_short_header_t);
    
            //dump_raw("Tx_ELL_HDR", &Tx_ELL_HDR, sizeof(WMBUS_ell_short_header_t));    //javi
        }
    
        if((data_ptr != NULL) && (data_len !=0) && (wmbus_params.tpl.security_mode == 7)){
            //afl
            memcpy(&tmp_buf[*tmp_length_p], afl_fixed, afl_fixed_len);
            *tmp_length_p += afl_fixed_len;
        }
        
        //tpl
        memcpy(&tmp_buf[*tmp_length_p], tpl_apl, tpl_apl_pos);
        *tmp_length_p += tpl_apl_pos;
        //free(tpl);
    
        //printf("tx_length=%d, %d, %d, %d,\n", tx_length, sizeof(WMBUS_ell_short_header_t), afl_fixed_len, pos); //javi
    
        /* Process DLL */
        Tx_DLL_HDR.len_field = (uint8_t)(*tmp_length_p -1);   //Len does not include itself
    
        Tx_DLL_HDR.c_field.detailed.primary = wmbus_params.wmbus_primary;
        if(wmbus_params.wmbus_primary){
            Tx_DLL_HDR.c_field.detailed.fcv_dfc = wmbus_params.wmbus_FCV;
            if(wmbus_params.wmbus_FCV){
                Tx_DLL_HDR.c_field.detailed.fcb_acd = wmbus_params.wmbus_FCB;
            }else{
                Tx_DLL_HDR.c_field.detailed.fcb_acd = 0;
            }
        }else{
            Tx_DLL_HDR.c_field.detailed.fcv_dfc = wmbus_params.wmbus_DFC;
            Tx_DLL_HDR.c_field.detailed.fcb_acd = wmbus_params.wmbus_ACD;
        }
        Tx_DLL_HDR.c_field.detailed.function_code = wmbus_link_get_func_code();
    
        PUT_LE_16(&(Tx_DLL_HDR.address.manuf ), WMBUSframe_Chars2MField(wmbus_params.wmbus_manuf));
        PUT_LE_32(&(Tx_DLL_HDR.address.dev_id), wmbus_params.wmbus_device_id);
    
        Tx_DLL_HDR.address.version = wmbus_params.wmbus_version;
        Tx_DLL_HDR.address.dev_type = wmbus_params.wmbus_device_type;
        
        memcpy(tmp_buf, &Tx_DLL_HDR, sizeof(WMBUS_dll_header_t));
        //dump_raw("tx_in_flight_buffer for next", tmp_buf, *tmp_length_p); //javi.dbg
        WMBUS_DBG_DUMP_MSG_PRINTF(WMBUS_DBG_MSG_DEBUG, "next tx_in_flight", tmp_buf, *tmp_length_p); //javi.dbg
}

void wmbus_link_GW_pre_encryption_clean(vodi){
    connection_p->tx_in_flight_length =0;
}

void wmbus_link_GW_pre_encryption(uint32_t id, uint8_t *data, uint16_t len){
    /* Check whitelist */
    if(!wmbus_link_gw_find_WL_by_ID(id)){
        printf("Not find the device(0x%x) in whitelist\n", id);
        return;
    }
    /* Stored the address of Meter then fill into the LTL header then used for creating Tx packet */
    wmbus_params.tpl.addr.dev_id = wmbus_whitelist_entry->id;
    wmbus_params.tpl.addr.manuf = WMBUSframe_Chars2MField(wmbus_whitelist_entry->manufacturer);
    wmbus_params.tpl.addr.version = wmbus_whitelist_entry->version;
    wmbus_params.tpl.addr.dev_type = wmbus_whitelist_entry->devType;

    wmbus_params.tpl.addr.dev_type = wmbus_whitelist_entry->tx_security_mode;

   /* Add Meter into the connectin table */
    if(wmbus_link_add_connection(&wmbus_params.tpl.addr) == 0){
        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "wmbus_link_GW_pre_encryption() for ID: 0x%4x) \n", id);
    }
    else{
        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Join ID: 0x%4x  into the connection table\n", id);
    }

    //rb_p had be updated to the latest entry when add into connection table
    wmbus_link_ring_buffer_write(data, len);

    //Update the correct sub state
    WMBUS_config.sub_state = wmbus_whitelist_entry->sub_state;

    /*
    //Note: GW does not create pre-encryption packet when it waits the response,
    //otherwise, the state out of sync.
    */
    if(WMBUS_config.sub_state == W4_RSP_RX){
        if(connection_p->tx_in_flight_length == 0){
            WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Try to add special tx_in_flight!!!\n");    //javi
            wmbus_link_create_packet_next(data, len);
        }
    }
    else{
        if(connection_p->tx_in_flight_length == 0){
            WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "!!! Try to add tx_in_flight\n");    //javi
            wmbus_params.wmbus_primary = 1;
            wmbus_link_create_packet(data, len);
            wmbus_params.wmbus_primary = 0;
        }
    }
 }

 void wmbus_link_GW_next_pre_encryption(uint32_t id){
    /* Check whitelist */
    if(!wmbus_link_find_connection_by_id(id)){
        printf("Not find the device(0x%x) in connection table\n", id);
        return;
    }

    if(wmbus_link_ring_buffer_read_next(wmbus_read_data, &wmbus_read_length)){
        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "There is next data to be pre-encryption\n");   //javi

        //There is next one data, pre-encrypt that
        wmbus_link_create_packet_next(wmbus_read_data, wmbus_read_length);
    }
    else{
        //There is no next one data, clean the length of pre-encryption
        connection_p->tx_in_flight_length = 0;
        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "There is no next one data, clean the length of pre-encryption and gen NULL packet\n");   //javi
        wmbus_link_create_packet_next(NULL, 0);
    }
 }
#endif

uint16_t wmbus_link_create_packet_for_silabs(uint8_t *buffer, uint8_t fun_code, uint8_t ci_field, uint8_t* readout_data, uint16_t len, bool periodic, bool encrypt){
	uint8_t *payload_ptr = buffer + sizeof(WMBUS_dll_header_t) + sizeof(WMBUS_stl_header_t);
	uint8_t *stl_ptr = buffer + sizeof(WMBUS_dll_header_t);
	uint8_t *dll_ptr = buffer;
	//setup the payload before the headers, so we'll know the length
	uint16_t frame_length = 0;

    //printf("%s()\n", __func__);//javi
   	//printf("fun_code=0x%x, acc_no=0x%x\n", fun_code, wmbus_access_number);   //javi
    if(buffer == NULL){
        return 0;
    }


	if ( encrypt ) { //Add 2 Bytes AES check
        frame_length += wmbus_link_add_idle_filler(payload_ptr, 2);
	}

	// Add all data to frame
    if(readout_data != NULL){
        //memcpy(payload_ptr, readout_data, len);
        memcpy(payload_ptr + frame_length, readout_data, len);
        frame_length += len;
    }

	//continue with STL header, since encryption could change the length
	//replace length with the new length
    if(wmbus_params.wmbus_primary){
    	frame_length = setup_stl_header_for_silabs(stl_ptr, encrypt ? 5 : 0, ci_field, wmbus_params.wmbus_access_number,
    										wmbus_params.wmbus_accessibility, periodic, payload_ptr, frame_length);
    }
    else{
    //printf("Rx_STL_HDR.access_number=0x%x\n", Rx_STL_HDR.access_number);   //javi
    	frame_length = setup_stl_header_for_silabs(stl_ptr, encrypt ? 5 : 0, ci_field, Rx_STL_HDR.access_number,
    										wmbus_params.wmbus_accessibility, periodic, payload_ptr, frame_length);
    }
    //printf("Size of WMBUS_conf_word_t: %zu , WMBUS_stl_header_t: %zu , WMBUS_dll_header_t: %zu bytes\n", sizeof(WMBUS_conf_word_t), sizeof(WMBUS_stl_header_t), sizeof(WMBUS_dll_header_t));	//javi

	//add the header lengths to frameLnegth
	frame_length += sizeof(WMBUS_dll_header_t) + sizeof(WMBUS_stl_header_t);

	//finally, set up the DLL header
	if(wmbus_params.wmbus_primary){
        //setup_dll_header_for_silabs(dll_ptr, false, frame_length, wmbus_function_code, Primary, FCV, FCB);
        setup_dll_header_for_silabs(dll_ptr, false, frame_length, fun_code, wmbus_params.wmbus_primary, wmbus_params.wmbus_FCV, (wmbus_params.wmbus_FCV > 0)?wmbus_params.wmbus_FCB:0);
    }else{
	    setup_dll_header_for_silabs(dll_ptr, false, frame_length, fun_code, wmbus_params.wmbus_primary, wmbus_params.wmbus_DFC, wmbus_params.wmbus_ACD);
    }
	return frame_length;
}

static const uint8_t STM_UD_PLD[]={
 0x0F, 0x7F, 0x00, 0x01, 0x02, 0x03, 0x04
};

static const uint8_t TI_NR_PLD[] = { 0x06, 0x6D, 0x86, 0x11, 0x00, 0x01, 0x01, 0x00,
                    0x0C, 0x13, 0x27, 0x04, 0x85, 0x02, 0x0B, 0x3B,
                    0x27, 0x01, 0x00};



void wmbus_link_api_gen_packet(uint8_t *data_ptr, uint16_t data_len){
    //printf("%s()\n", __func__);//javi
	//Create packet conetent to send and store to tx_buffer
#if !WMBUS_ENCRYPT
    //Not support encryption, so enforce to disable encryption
    wmbus_params.wmbus_security_mode = 0;
#endif

#if WMBUS_SUPPORT_SILABS
#ifdef FIXED_DATA
	tx_length = wmbus_link_create_packet_for_silabs(tx_buffer, wmbus_link_get_func_code(), wmbus_params.wmbus_ci_field, staticData_1, staticData_1_size, true, wmbus_params.wmbus_security_mode);	
#else
    tx_length = wmbus_link_create_packet_for_silabs(tx_buffer, wmbus_link_get_func_code(), wmbus_params.wmbus_ci_field, data_ptr, data_len, true, wmbus_params.wmbus_security_mode);
#endif

    if(tx_length == 0){
        printf("wmbus_create_packet_for_silabs fail\n");
        return;
    }

    memcpy(&Tx_DLL_HDR, tx_buffer, sizeof(WMBUS_dll_header_t));
    memcpy(&Tx_STL_HDR, tx_buffer + sizeof(WMBUS_dll_header_t), sizeof(WMBUS_stl_header_t));

#else
    #ifdef WMBUS_GW_PREENCRYPTION
    if(wmbus_link_get_role() == WMBUS_GW){
        if(data_ptr && (data_len > 0 )){
            if(connection_p->tx_in_flight_length > 0){
                //There are data in the connection to be sent that had been pre-encrypted
                memcpy(tx_buffer, connection_p->tx_in_flight_buffer, connection_p->tx_in_flight_length);
                tx_length = connection_p->tx_in_flight_length;
//dump_raw("will send tx_in_flight_buffer", connection_p->tx_in_flight_buffer, connection_p->tx_in_flight_length);
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Will send tx_in_flight_length: %d\n", connection_p->tx_in_flight_length);  //javi
                WMBUS_DBG_DUMP_MSG_PRINTF(WMBUS_DBG_MSG_DEBUG, "tx_in_flight_buffer", connection_p->tx_in_flight_buffer, connection_p->tx_in_flight_length); //javi.dbg
            }
            else{
                //Pre-encryption had generate empty packet in tx_buffer to be send out directly
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "There is no next data to be pre-encrypt\n");  //javi
            }
        }
        else{
            //May pre-create NULL packet to speed up?
            wmbus_link_create_packet(NULL, 0);
        }
    }
    else{
        wmbus_link_create_packet(data_ptr, data_len);
    }
    #else   //WMBUS_GW_PREENCRYPTION
    wmbus_link_create_packet(data_ptr, data_len);
    #endif  //WMBUS_GW_PREENCRYPTION
#endif
}

void wmbus_link_tx_test_packet(uint8_t test_case){
    switch (test_case) {
        case 1:
            memcpy(tx_buffer, staticData_1, staticData_1_size);
            tx_length = staticData_1_size;
            break;
        case 2:
            memcpy(tx_buffer, staticData_2, staticData_2_size);
            tx_length = staticData_2_size;
            break;
        case 3:
            memcpy(tx_buffer, staticData_3, staticData_3_size);
            tx_length = staticData_3_size;
            break;

        default:
            break;
    }

    platform_rf_tx_frame(tx_buffer, tx_length);
}


void wmbus_link_tx_packet_directly(void){
    platform_rf_tx_frame(tx_buffer, tx_length);
}

#if 0   //Implement CRC by HW
/* ---------- CRC-16 FT3 (EN 60870-5-1 / OMS) ----------
 * Poly: x^16 + x^13 + x^12 + x^11 + x^10 + x^8 + x^6 + x^5 + x^2 + 1
 *       (MSB-first impl uses 0x8F57)
 * Init: 0x0000
 * Final: one's complement (crc ^= 0xFFFF)
 * Bit order: MSB-first (no reflection)
 * Output on the wire: LSB first (low byte, then high byte)
 * ------------------------------------------------------ */
static inline uint16_t crc16_ft3_init(void) { return 0x0000; }

static inline uint16_t crc16_ft3_update(uint16_t crc, const void *buf, size_t len)
{
    const uint8_t *p = (const uint8_t *)buf;
    while (len--) {
        crc ^= (uint16_t)(*p++) << 8;      //MSB-first
        for (int i = 0; i < 8; ++i) {
            if (crc & 0x8000)
                crc = (uint16_t)((crc << 1) ^ 0x3D65);
            else
                crc <<= 1;
        }
    }
    return crc;
}

static inline uint16_t crc16_ft3_finish(uint16_t crc)
{
    return (uint16_t)(crc ^ 0xFFFF);    //one's complement
}

static inline uint16_t crc16_ft3_compute(const void *buf, size_t len)
{
    return crc16_ft3_finish(crc16_ft3_update(crc16_ft3_init(), buf, len));
}

static bool crc16_match_lohi_or_hilo(uint16_t crc, uint8_t c0, uint8_t c1) {
    return ( ((crc & 0xFF) == c0 && (crc >> 8) == c1) ||
             ((crc & 0xFF) == c1 && (crc >> 8) == c0) );
}

#endif

uint8_t wmbus_link_parsing_packet_header(uint8_t *rx_buffer){
    //printf("%s()\n", __func__);//javi

    uint16_t idx = 0;
    uint16_t rx_buffer_len = rx_buffer[0];

    if (!rx_buffer) {
        printf("rx_buffer is NULL\n");
        return -1;
    }
    if (rx_buffer_len == 0) {
        printf("payload length is 0\n");
        return -1;
    }
//    dump_raw("rx_buffer no CRC", rx_buffer, rx_buffer_len+1);   //javi.dbg

	memset(&Rx_DLL_HDR, 0, sizeof(WMBUS_dll_header_t));

	Rx_DLL_HDR.len_field = rx_buffer[idx+0];
	Rx_DLL_HDR.c_field.raw = rx_buffer[idx+1];
    Rx_DLL_HDR.address.manuf = LOAD_LE_16(&rx_buffer[idx+2]);
    Rx_DLL_HDR.address.dev_id = LOAD_LE_32(&rx_buffer[idx+4]);
	Rx_DLL_HDR.address.version = rx_buffer[idx+8];
	Rx_DLL_HDR.address.dev_type = rx_buffer[idx+9];
    idx+=10;

    if(wmbus_link_get_role() == WMBUS_GW){
        /* Check whitelist */
        if(!wmbus_link_gw_find_WL_by_ID(Rx_DLL_HDR.address.dev_id)){
            //Not find the device in whitelist
            if(wmbus_valid_en){
                //Require to verify the device, so ignore the packet and return
                return -1;
            }
            else{
                //Not verify the visiting device, so join it into whitelist
                WMBUS_whitelist_t wl_entry = {0};
                wl_entry.id = Rx_DLL_HDR.address.dev_id;
                WMBUSframe_MField2Chars(Rx_DLL_HDR.address.manuf, &wl_entry.manufacturer[0]);
                wl_entry.version = Rx_DLL_HDR.address.version;
                wl_entry.devType = Rx_DLL_HDR.address.dev_type;
                wl_entry.sub_state = WMBUS_config.sub_state;
                /* tx_security_mode will be updated into wmbus_whitelist_entry later */
                //wl_entry.tx_security_mode
                wmbus_link_gw_add_device2WL(&wl_entry);
            }
        }

        if(WMBUS_config.sub_state == SUBSTATE_GW_STANDBY){
            /* Pass whitelist verify so join to connection table */
            WMBUS_Address dev_info = {0};
            dev_info.dev_id = Rx_DLL_HDR.address.dev_id;
            dev_info.manuf = Rx_DLL_HDR.address.manuf;
            dev_info.version = Rx_DLL_HDR.address.version;
            dev_info.dev_type = Rx_DLL_HDR.address.dev_type;
            
            if(wmbus_link_add_connection(&dev_info) == 0){   //validation fail
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Not join ID: 0x%4x\n", Rx_DLL_HDR.address.dev_id);
            }
            else{
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Join ID: 0x%4x  into the connection table\n", Rx_DLL_HDR.address.dev_id);
            }
        }
        
        /* Stored the address of Meter then fill into the LTL header then used for creating Tx packet */
        wmbus_params.tpl.addr.manuf = Rx_DLL_HDR.address.manuf;
        wmbus_params.tpl.addr.dev_id = Rx_DLL_HDR.address.dev_id;
        wmbus_params.tpl.addr.version = Rx_DLL_HDR.address.version;
        wmbus_params.tpl.addr.dev_type = Rx_DLL_HDR.address.dev_type;
    }
//    print_wmbus_dll_header(&Rx_DLL_HDR);    //javi.dbg

    // ELL CI: 0x8C
    if(idx + 3 <= rx_buffer_len && rx_buffer[idx] == WMBUS_CI_EXTENDED_LINK_LAYER1){
        WMBUS_ell_short_header_t *ell_header = (WMBUS_ell_short_header_t *)(&rx_buffer[idx]);
    	memset(&Rx_ELL_HDR, 0, sizeof(WMBUS_ell_short_header_t));
    	memcpy(&Rx_ELL_HDR, ell_header, sizeof(WMBUS_ell_short_header_t));

        idx += sizeof(WMBUS_ell_short_header_t);

        //debug
//        print_wmbus_ell_header(&Rx_ELL_HDR);    //javi.dbg
    }
    else{
//        printf("No ELL (CI!=0x8C so there is no ELL header)\n");    //javi
//        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "No ELL (CI!=0x8C so there is no ELL header)\n");  //javi.dbg
    }

    if((idx + 2 <= rx_buffer_len) && (rx_buffer[idx] == WMBUS_CI_AUTHENTICATION_FRAGMENTATION)){
        uint8_t *tmp_afl_header = &rx_buffer[idx];
    	uint8_t off = 0;
    	memset(&Rx_AFL_HDR, 0, sizeof(WMBUS_afl_header_t));

    	Rx_AFL_HDR.ci = tmp_afl_header[off+0];  /* 0x90 */
        Rx_AFL_HDR.afll = tmp_afl_header[off+1];    /* N bytes AFTER AFLL */
        off += 2;

        //printf("AFL CI=0x%02X  AFLL= %u (0x%02X)\n", Rx_AFL_HDR.ci, Rx_AFL_HDR.afll, Rx_AFL_HDR.afll);   //javi

        uint8_t *afl_body = tmp_afl_header + off;
        uint8_t afl_len = Rx_AFL_HDR.afll;
        uint8_t i = 0;

        // FCL (2B, LSB-first)
        Rx_AFL_HDR.fcl.raw = LOAD_LE_16(&afl_body[0]);
        i += 2;

        // MCL
        if(FCL_HAS_MCL(Rx_AFL_HDR.fcl.raw)){
            Rx_AFL_HDR.mcl.raw = afl_body[i++];
            Rx_AFL_HDR.mac_len = wmbus_at_to_taglen(Rx_AFL_HDR.mcl.detailed.at);
            //printf("Rx_AFL_HDR.mcl.raw=0x%x, Rx_AFL_HDR.mac_len=%d\n", Rx_AFL_HDR.mcl.raw, Rx_AFL_HDR.mac_len);    //javi
        }

        //KIP
        if(FCL_HAS_KI(Rx_AFL_HDR.fcl.raw)){ 
            if(afl_len < i+2) return -1; 

            Rx_AFL_HDR.ki.raw = LOAD_LE_16(&afl_body[i]);
            //printf("i=%d, Rx_AFL_HDR.ki.raw=0x%x\n", i, Rx_AFL_HDR.ki.raw);    //javi
            i += 2; 
        }

        // MCRP
        if(FCL_HAS_MCR(Rx_AFL_HDR.fcl.raw)){
            if(afl_len < i+4) return -1;

            Rx_AFL_HDR.mcr = LOAD_LE_32(&afl_body[i]);
            //printf("i=%d, Rx_AFL_HDR.mcr=0x%08x\n", i, Rx_AFL_HDR.mcr);    //javi
            i += 4;
        } else {
            Rx_AFL_HDR.mcr= 0;
        }

        // MACP
        if(FCL_HAS_MAC(Rx_AFL_HDR.fcl.raw)){
            Rx_AFL_HDR.mac_len = wmbus_at_to_taglen(MCL_AT(Rx_AFL_HDR.mcl.detailed.at));
            if(afl_len < i + Rx_AFL_HDR.mac_len) return -1;

            // truncate 8Bytes MAC into AFL(Mode-7)
            memcpy(Rx_AFL_HDR.mac, &afl_body[i], Rx_AFL_HDR.mac_len);
            //printf("i=%d, MAC start\n", i);    //javi
            //dump_raw("MAC", (uint8_t *)Rx_AFL_HDR.mac, Rx_AFL_HDR.mac_len); //javi

            i += Rx_AFL_HDR.mac_len;
        }

        // MLP
        if(FCL_HAS_ML(Rx_AFL_HDR.fcl.raw)){ 
            if(afl_len < i+2) return -1;

            Rx_AFL_HDR.ml = LOAD_LE_16(&afl_body[i]);
            //printf("i=%d, Rx_AFL_HDR.ml=0x%x\n", i, Rx_AFL_HDR.ml);    //javi
            i += 2; 
        }

        off += afl_len;
        //printf("off += afl_len, off=%d, afl_len=%d\n", off,  afl_len);    //javi

        idx += off;
        //printf("idx+= off, idx=%d, off=%d\n", idx, off);    //javi
        //dump_raw("Rx_AFL tmp_afl_header ", tmp_afl_header, off);    //javi
    }
    else{
        //printf("No AFL (CI!=0x90 so there is no AFL header)\n");    //javi
        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "No AFL (CI!=0x90 so there is no AFL header)\n");
    }

    uint8_t *tpl_ct =NULL;
    uint16_t tpl_ct_len = 0;
    uint8_t TPL_header_type = WMBUS_TPL_HDR_SHORT;
    //uint8_t security_mode = 0;
    if(wmbus_params.wmbus_role == WMBUS_METER){ //Meter received the LTL from GW
        //security_mode = rx_buffer[idx+12] & 0x1F;
        wmbus_params.tpl.security_mode = rx_buffer[idx+12] & 0x1F;
        TPL_header_type = WMBUS_TPL_HDR_LONG;
    }
    else{   //GW  received the STL from Meter
        //security_mode = rx_buffer[idx+4] & 0x1F;
        wmbus_params.tpl.security_mode = rx_buffer[idx+4] & 0x1F;

        /* Store the security mode of Meter into whitelist */
        wmbus_whitelist_entry->tx_security_mode = rx_buffer[idx+4] & 0x1F;
        TPL_header_type = WMBUS_TPL_HDR_SHORT;
    }

    //mode 0
    if(wmbus_params.tpl.security_mode == 0){
        //printf("The parsing PKT is security mode 0 !!!\n"); //javi
        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "The parsing PKT is security mode 0\n");
    }

    //if(/*idx + 6 <= rx_buffer_len &&*/ ((rx_buffer[idx] == 0x7A)||(rx_buffer[idx] == 0x8A))){
    //if(wmbus_check_tpl_header_type(rx_buffer[idx]) == WMBUS_TPL_HDR_SHORT){
    if(TPL_header_type == WMBUS_TPL_HDR_SHORT){
        //WMBUS_stl_header_t *stl_header = (WMBUS_stl_header_t *)(&rx_buffer[idx]);
        //WMBUS_stl_header_t *stl_header = (WMBUS_stl_header_t*)(body + idx);
        //dump_raw("stl_header", (uint8_t *)stl_header, sizeof(WMBUS_stl_header_t));

    	memset(&Rx_STL_HDR, 0, sizeof(WMBUS_stl_header_t));
    	//memcpy(&Rx_STL_HDR, stl_header, sizeof(WMBUS_stl_header_t));

        Rx_STL_HDR.ci_field = rx_buffer[idx++];
        Rx_STL_HDR.access_number = rx_buffer[idx++];
        Rx_STL_HDR.status = rx_buffer[idx++];
        Rx_STL_HDR.conf_word.raw = LOAD_LE_16(&rx_buffer[idx]);
        idx +=2;

        if(wmbus_params.tpl.security_mode == 7){
            Rx_STL_HDR.conf_ext.raw = rx_buffer[idx++];
        }
//        print_wmbus_stl_header(&Rx_STL_HDR, wmbus_params.tpl.security_mode);    //javi.dbg

        //printf("idx=%d after Short TPL header()\n", idx);    //javi

        tpl_ct =(uint8_t *)(rx_buffer + idx);
        tpl_ct_len =1 + rx_buffer_len - idx;
//        dump_raw("raw data", tpl_ct, tpl_ct_len); //javi.dbg
    }
    //else if(/*idx + 13 <= rx_buffer_len &&*/ ((rx_buffer[idx] == 0x5B) ||(rx_buffer[idx] == 0x80))){
    //else if(TPL_header_type == WMBUS_TPL_HDR_LONG){
    else{   //Meter receive
    	memset(&Rx_LTL_HDR, 0, sizeof(WMBUS_ltl_header_t));

        Rx_LTL_HDR.ci_field = rx_buffer[idx++];
        Rx_LTL_HDR.ltl_address.id = LOAD_LE_32(&rx_buffer[idx]);
        idx += 4;

        if(wmbus_params.wmbus_device_id != Rx_LTL_HDR.ltl_address.id){
            /* Meter receives the wrong packet not indicated to itself */
            WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_ERROR, "!!!Meter's ID(0x%x) differs from LTL ID(0x%x)!!!\n", wmbus_params.wmbus_device_id, Rx_LTL_HDR.ltl_address.id);
            return -1;
        }

        Rx_LTL_HDR.ltl_address.manufacturer = LOAD_LE_16(&rx_buffer[idx]);
        idx += 2;

        Rx_LTL_HDR.ltl_address.version = rx_buffer[idx++];
        Rx_LTL_HDR.ltl_address.device_type = rx_buffer[idx++];
        Rx_LTL_HDR.access_number = rx_buffer[idx++];
        Rx_LTL_HDR.status = rx_buffer[idx++];

        Rx_LTL_HDR.conf_word.raw = LOAD_LE_16(&rx_buffer[idx]);
        idx += 2;

        if(wmbus_params.tpl.security_mode == 7){
            Rx_LTL_HDR.conf_ext.raw = rx_buffer[idx++];
        }

//        print_wmbus_ltl_header(&Rx_LTL_HDR, wmbus_params.tpl.security_mode);    //javi.dbg

        //printf("idx=%d after Long TPL header\n", idx);    //javi

        tpl_ct =(uint8_t *)(rx_buffer + idx);
        tpl_ct_len =1 + rx_buffer_len - idx;
//        dump_raw("raw data", tpl_ct, tpl_ct_len); //javi.dbg
    }

	/* To avoid read invalid buffer location */	
	if(wmbus_link_get_role() == WMBUS_GW){
		if(Rx_DLL_HDR.c_field.detailed.function_code != WMBUS_FUNCTION_SND_IR){
#if 0   //old design to be removed
			if(wmbus_link_find_connection_by_id(Rx_DLL_HDR.address.dev_id) == NULL){
				WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "The MTR ID is 0x%4x and does not exist in the connection table\n", Rx_DLL_HDR.address.dev_id);
				if(wmbus_valid_en){
					return -1;
				}
				else{
                    WMBUS_Address dev_info = {0};
                    dev_info.dev_id = Rx_DLL_HDR.address.dev_id;
                    dev_info.manuf = Rx_DLL_HDR.address.manuf;
                    dev_info.version = Rx_DLL_HDR.address.version;
                    dev_info.dev_type = Rx_DLL_HDR.address.dev_type;
                    //dev_info.security_mode = wmbus_params.tpl.security_mode;
                    uint8_t ret = 1;
                    if (g_valid_meter_cb) {
                        g_valid_meter_cb(&dev_info, &ret);
                    }

                    if(ret == 0){   //validation fail
                        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Valid connection regiester fail (ID: 0x%4x) \n", Rx_DLL_HDR.address.dev_id);
                        return -1;
                    }
                    else{
                        wmbus_link_add_connection(&dev_info);
                        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Join ID: 0x%4x  into the connection table\n", Rx_DLL_HDR.address.dev_id);
                    }
				}
			}
			else{
				wmbus_link_find_tx_queue_by_id(Rx_DLL_HDR.address.dev_id);  
			}
#else
            wmbus_link_find_tx_queue_by_id(Rx_DLL_HDR.address.dev_id);
#endif
		}
		else{
			/* Assign the generic tx queue of GW(rb) to the tmp tx queue(rb_p) */
			wmbus_link_update_tx_queue_ptr();
		}
	}

	//L-field did not be counted, so it is necessary to add 1 byte
	if(wmbus_link_get_role() == WMBUS_METER){
        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "MTR receives raw data (len = %d) from ID: 0x%x, ACC(ELL=0x%x, LTL=0x%x) \n", tpl_ct_len, connection_p->id, Rx_ELL_HDR.access_number, Rx_LTL_HDR.access_number);

		received_payload_len = tpl_ct_len;
		memcpy(received_payload, tpl_ct, received_payload_len);
	}
	else{	//GW
        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "GW receives data (len = %d) from ID: 0x%x, ACC(ELL=0x%x, STL=0x%x) \n", tpl_ct_len, connection_p->id, Rx_ELL_HDR.access_number, Rx_STL_HDR.access_number);

        if(wmbus_link_find_connection_by_id(Rx_DLL_HDR.address.dev_id) == NULL){
			received_payload_len = tpl_ct_len;
			memcpy(received_payload, tpl_ct, received_payload_len);
			WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_DEBUG, "received_payload=0x%x, len=%d\n", received_payload, received_payload_len);
			//printf("the last part of parsing, received_payload_len=%d\n", received_payload_len);    //javi
			//dump_byte(received_payload, received_payload_len);   //javi
		}
		else{
			connection_p->rx_length = tpl_ct_len;
			memcpy(connection_p->rx_buffer, tpl_ct, connection_p->rx_length);
			WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_DEBUG, "rx_buffer=0x%x, rx_length =%d \n", connection_p->id, connection_p->rx_buffer, connection_p->rx_length);
			//printf("connection_p->id=0x%x, rx_buffer=0x%x, rx_length =%d \n", connection_p->id, connection_p->rx_buffer, connection_p->rx_length);	//javi
			//dump_byte(connection_p->rx_buffer, connection_p->rx_length);   //javi
		}
	}
    return 0;
}

uint8_t wmbus_link_parsing_packet_header_for_silabs(uint8_t *rx_buffer){
    //printf("%s()\n", __func__);//javi
	uint8_t *tmp_p = NULL;

    if (!rx_buffer) {
        printf("rx_buffer is NULL\n");
        return -1;
    }
	
	WMBUS_dll_header_t *dll_header = (WMBUS_dll_header_t *) rx_buffer;
	WMBUS_stl_header_t *stl_header = (WMBUS_stl_header_t*)(rx_buffer + sizeof(WMBUS_dll_header_t));
	tmp_p = rx_buffer + sizeof(WMBUS_dll_header_t) + sizeof(WMBUS_stl_header_t);

    if (dll_header->len_field == 0) {
        printf("payload length is 0\n");
        return -1;
    }

	memset(&Rx_DLL_HDR, 0, sizeof(WMBUS_dll_header_t));
	memcpy(&Rx_DLL_HDR, dll_header, sizeof(WMBUS_dll_header_t));

	memset(&Rx_STL_HDR, 0, sizeof(WMBUS_stl_header_t));
	memcpy(&Rx_STL_HDR, stl_header, sizeof(WMBUS_stl_header_t));

	WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Received PKT: 0x%x(0x%x)\n", Rx_DLL_HDR.c_field.detailed.function_code, Rx_STL_HDR.access_number);   //javi

	/* To avoid read invalid buffer location */	
	if(wmbus_link_get_role() == WMBUS_GW){
		if(Rx_DLL_HDR.c_field.detailed.function_code != WMBUS_FUNCTION_SND_IR){
			if(wmbus_link_find_connection_by_id(Rx_DLL_HDR.address.dev_id) == NULL){
				WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "The MTR ID is 0x%4x and does not exist in the connection table\n", Rx_DLL_HDR.address.dev_id);
				if(wmbus_valid_en){
					return -1;
				}
				else{
                    WMBUS_Address dev_info;
                    dev_info.dev_id = Rx_DLL_HDR.address.dev_id;
                    dev_info.manuf = Rx_DLL_HDR.address.manuf;
                    dev_info.version = Rx_DLL_HDR.address.version;
                    dev_info.dev_type = Rx_DLL_HDR.address.dev_type;

					wmbus_link_add_connection(&dev_info);

					WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Not valid connection regiester so join ID 0x%4x  into the connection table\n", Rx_DLL_HDR.address.dev_id);
				}
			}
			else{
				wmbus_link_find_tx_queue_by_id(Rx_DLL_HDR.address.dev_id);  
			}
		}
		else{
			/* Assign the generic tx queue of GW(rb) to the tmp tx queue(rb_p) */
			wmbus_link_update_tx_queue_ptr();
		}
	}

	//L-field did not be counted, so it is necessary to add 1 byte
	if(wmbus_link_get_role() == WMBUS_METER){
		received_payload_len = dll_header->len_field + 1 - sizeof(WMBUS_dll_header_t) - sizeof(WMBUS_stl_header_t);
		memcpy(received_payload, tmp_p, received_payload_len);
	}
	else{	//GW
        if(wmbus_link_find_connection_by_id(Rx_DLL_HDR.address.dev_id) == NULL){
			received_payload_len = dll_header->len_field + 1 - sizeof(WMBUS_dll_header_t) - sizeof(WMBUS_stl_header_t);
			memcpy(received_payload, tmp_p, received_payload_len);
			//printf("received_payload_len=%d\n", received_payload_len);//javi
			//dump_byte(received_payload, received_payload_len);   //javi
		}
		else{
			connection_p->rx_length = dll_header->len_field + 1 - sizeof(WMBUS_dll_header_t) - sizeof(WMBUS_stl_header_t);
			memcpy(connection_p->rx_buffer, tmp_p, connection_p->rx_length);
			//printf("connection_p->id=0x%x, rx_buffer=0x%x, rx_length =%d \n", connection_p->id, connection_p->rx_buffer, connection_p->rx_length);	//javi
			//dump_byte(connection_p->rx_buffer, connection_p->rx_length);   //javi
		}
	}

    return 0;
}

uint8_t wmbus_link_api_parsing_packet(void){
#if WMBUS_SUPPORT_SILABS
    return wmbus_link_parsing_packet_header_for_silabs((unsigned char *)wmbus_bufAddr);
#else
    return wmbus_link_parsing_packet_header((unsigned char *)wmbus_bufAddr);
#endif
}

uint8_t wmbus_link_extract_payload_from_decrypted(const uint8_t *decrypted, uint8_t decrypted_len,
                                   uint8_t *payload_out, uint8_t *payload_len_out)
{
    if (decrypted_len < 2){ //with Decryption Verification Field: 2 bytes
        return -1;
    }

    // Decryption Verification Field is 0x2F 0x2F
    if (decrypted[0] != 0x2F || decrypted[1] != 0x2F){
        return -2;
    }

    // Find out the last byte is not  0x2F
    uint8_t end = decrypted_len - 1;
    while (end >= 2 && decrypted[end] == 0x2F) {
        end--;
    }

    // if end < 2, means all padding after 0x2F 0x2F => payload is empty
    if (end < 2) {
        *payload_len_out = 0;
        return 0; //success and empty payload
    }

    // Restore payload
    uint8_t payload_len = end - 1; 
    // Start from 0x2F 0x2F  to end
    memcpy(payload_out, decrypted + 2, payload_len);
    *payload_len_out = payload_len;

    return 0;
}

void wmbus_link_handle_payload(void){
    uint8_t result = 0;
    result = wmbus_link_extract_payload_from_decrypted(pt_back, pt_back_len, decrypt_data2APP, &decrypt_data2APP_len);

    if(result < 0){
        printf("Extract payload fail!!!\n");
        return;
    }
    
    /* Inform user*/
    if(decrypt_data2APP_len == 0){
        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Notify APP that receive empty packet\n");
    }
    else{
        //WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "!!!!Inform user!!!!\n"); //javi
        if (g_payload_cb) {
            g_payload_cb(pt_owner_id, decrypt_data2APP, decrypt_data2APP_len);
        }
        if(wmbus_link_get_role() == WMBUS_GW){
            if (g_connection_table_cb) {
                g_connection_table_cb();
            } 
        }
    }
}

void wmbus_link_api_notify_data2APP(void){
    //WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "%s()\n", __func__);//javi
//0x72: LTL
//0x8B: LTL
    if( (Rx_STL_HDR.ci_field == WMBUS_CI_EN13757_3_APPLICATION_SHORT)   //0x7A
        || (Rx_STL_HDR.ci_field == WMBUS_CI_EN13757_3_TRANSPORT_FROM_METER_SHORT)   //0x8A
        || (Rx_LTL_HDR.ci_field == WMBUS_CI_EN13757_3_TRANSPORT_TO_METER_LONG)  //0x80
        || (Rx_LTL_HDR.ci_field == WMBUS_CI_MBUS_DATA_TO_METER_LONG)){  //0x5B
        //check content of STL header

        pt_owner_id = Rx_DLL_HDR.address.dev_id;
        if(wmbus_link_get_role() == WMBUS_METER){
            pt_back = received_payload;
            pt_back_len = received_payload_len;
        }
        else{
            if(wmbus_link_find_connection_by_id(Rx_DLL_HDR.address.dev_id) == NULL){
                pt_back = received_payload;
                pt_back_len = received_payload_len;
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "MTR does not register yet, received_payload_len=%d\n", received_payload_len);
            }
            else{
                pt_back = connection_p->rx_buffer;
                pt_back_len = connection_p->rx_length;
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Receive from MTR(id:0x%x) had registered, rx_length=%d\n", Rx_DLL_HDR.address.dev_id,connection_p->rx_length);
            }
        }

        if(wmbus_params.wmbus_role == WMBUS_METER){ //Meter received the LTL from GW
            wmbus_params.tpl.security_mode = (Rx_LTL_HDR.conf_word.raw >> 8) & 0x1F;
        }
        else{   //GW  received the STL from Meter
            wmbus_params.tpl.security_mode = (Rx_STL_HDR.conf_word.raw >> 8) & 0x1F;
        }

        if(wmbus_params.tpl.security_mode == 7){
            //uint8_t mac_in[512];
            uint8_t mac16[16];
            memset(mac16, 0, 16);
            memset(mac_in_rx, 0, 512);
            uint16_t mac_in_len = 0;

            if(Rx_AFL_HDR.fcl.detailed.mclp == 1){
               mac_in_rx[mac_in_len++] = Rx_AFL_HDR.mcl.raw;
            }
            if(Rx_AFL_HDR.fcl.detailed.kip ==1){
                PUT_LE_16(&mac_in_rx[mac_in_len], Rx_AFL_HDR.ki.raw);
                mac_in_len += 2;
            }
            if(Rx_AFL_HDR.fcl.detailed.mcrp == 1){
                PUT_LE_32(&mac_in_rx[mac_in_len], Rx_AFL_HDR.mcr);
                mac_in_len += 4;
            }
            if(Rx_AFL_HDR.fcl.detailed.mlp ==1){
                PUT_LE_16(&mac_in_rx[mac_in_len], Rx_AFL_HDR.ml);
                mac_in_len += 2;
            }
            
            //copy 6 byes from the first byte of TPDU 
            //if(Rx_STL_HDR.ci_field == 0x7A){
            if(wmbus_link_get_role() == WMBUS_GW){    //GW receive STL from MTR
                //CI/state/ACC/CF(2)/CFE
                mac_in_rx[mac_in_len++] = Rx_STL_HDR.ci_field;
                mac_in_rx[mac_in_len++] = Rx_STL_HDR.access_number;
                mac_in_rx[mac_in_len++] = Rx_STL_HDR.status;
                PUT_LE_16(&mac_in_rx[mac_in_len], Rx_STL_HDR.conf_word.raw);
                mac_in_len += 2;
                mac_in_rx[mac_in_len++] = Rx_STL_HDR.conf_ext.raw;
            }
            //else if(Rx_LTL_HDR.ci_field == 0x5B){
            else{
                //CI/ID(4)/Manu(2)/version/DeviceType/state/ACC/CF(2)/CFE
                mac_in_rx[mac_in_len++] = Rx_LTL_HDR.ci_field;
                PUT_LE_32(&mac_in_rx[mac_in_len], Rx_LTL_HDR.ltl_address.id);
                mac_in_len += 4;
                PUT_LE_16(&mac_in_rx[mac_in_len], Rx_LTL_HDR.ltl_address.manufacturer);
                mac_in_len += 2;
                mac_in_rx[mac_in_len++] = Rx_LTL_HDR.ltl_address.version;
                mac_in_rx[mac_in_len++] = Rx_LTL_HDR.ltl_address.device_type;
                mac_in_rx[mac_in_len++] = Rx_LTL_HDR.access_number;
                mac_in_rx[mac_in_len++] = Rx_LTL_HDR.status;
                PUT_LE_16(&mac_in_rx[mac_in_len], Rx_LTL_HDR.conf_word.raw);
                mac_in_len += 2;
                mac_in_rx[mac_in_len++] = Rx_LTL_HDR.conf_ext.raw;     //LSB
            }

            memcpy(mac_in_rx + mac_in_len, pt_back, pt_back_len);
            mac_in_len += pt_back_len;

//            printf("mac_in_len=%d, pt_back_len=%d\n", mac_in_len, pt_back_len);   //javi.dbg
//            dump_raw("mac_in_rx", mac_in_rx, mac_in_len);

            wmbus_link_key_derivation_to_parsingPKT();

            if(wmbus_link_get_role() == WMBUS_GW){   //Receive packet from Meter
                wise_wmbus_crypto_cmac_gen(Kmac, mac_in_rx, mac_in_len, mac16);
            }
            else{
                wise_wmbus_crypto_cmac_gen(Lmac, mac_in_rx, mac_in_len, mac16);
            }

//            dump_raw("MAC-16", mac16, 16);  //javi.dbg
            
            /* truncate 8Bytes MAC into AFL(Mode-7) */
            //dump_raw("Rx_AFL_HDR.mac", Rx_AFL_HDR.mac, Rx_AFL_HDR.mac_len);
            if(!memcmp(Rx_AFL_HDR.mac, mac16, Rx_AFL_HDR.mac_len)){
//                printf("Auth pass then decryption\n");  //javi.dbg

                uint8_t iv[16] = {0};   //mode 7 uses zero IV
                if(wmbus_link_get_role() == WMBUS_GW){   //Receive packet from Meter
                    int rc = wise_wmbus_aes128_cbc_decrypt(Kenc, iv, pt_back, pt_back_len, pt_back);
                }
                else{
                    int rc = wise_wmbus_aes128_cbc_decrypt(Lenc, iv, pt_back, pt_back_len, pt_back);
                }
//                printf("\n--- Decrypted %d bytes) ---\n", pt_back_len); //javi
//                dump_raw("pt_back", pt_back, pt_back_len);  //javi
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "security mode=7 and notify APP\n");    //javi

                wmbus_link_handle_payload();
            }
            else{
                printf("Auth fail\n");
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_ERROR, "Auth fail\n");    //javi
            }
        }
#if WMBUS_SUPPORT_SILABS
        else if (Rx_STL_HDR.conf_word.mode_0_5.mode == 5) {
#else
        else if(wmbus_params.tpl.security_mode == 5) {
#endif

        #if WMBUS_ENCRYPT
            uint8_t de_iv[16];
            //with long transport layer header, the address from the header should be used
#if WMBUS_SUPPORT_SILABS
            memcpy(de_iv, (uint8_t *)(&(Rx_DLL_HDR.address)), 8);
            memset(de_iv + 8, Rx_STL_HDR.access_number, 8);

            //printf("de_iv\n");  //javi
            dump_raw("de_iv", de_iv, 16);    //javi

            platform_crypto_decrypt(pt_back, pt_back, de_iv, pt_back_len);
#else
            if(wmbus_link_get_role() == WMBUS_GW){    //GW receive STL from MTR
                // Manufacturer (2 bytes, LSB first)
                PUT_LE_16(&de_iv[14] , Rx_DLL_HDR.address.manuf);

                // Identification (4 bytes, LSB first)
                PUT_LE_32(&de_iv[10] , Rx_DLL_HDR.address.dev_id);
                
                // Version / DevType
                de_iv[9] = Rx_DLL_HDR.address.version;
                de_iv[8] = Rx_DLL_HDR.address.dev_type;

                for (int i = 0; i < 8; i++){
                    de_iv[i] = Rx_STL_HDR.access_number;
                }

            }
            else{
                // Manufacturer (2 bytes, LSB first)
                PUT_LE_16(&de_iv[14] , Rx_LTL_HDR.ltl_address.manufacturer);

                // Identification (4 bytes, LSB first)
                PUT_LE_32(&de_iv[10] , Rx_LTL_HDR.ltl_address.id);

                // Version / DevType
                de_iv[9] = Rx_LTL_HDR.ltl_address.version;
                de_iv[8] = Rx_LTL_HDR.ltl_address.device_type;

                for (int i = 0; i < 8; i++){
                    de_iv[i] = Rx_LTL_HDR.access_number;
                }
            }

//            dump_raw("de_iv", de_iv, 16);    //javi.dbg

			wise_wmbus_aes128_cbc_decrypt(wmbus_link_get_encrypt_key(), de_iv, pt_back, pt_back_len, pt_back);
//			dump_raw("mode5 pt_back", pt_back, pt_back_len);    //javi.dbg
#endif
            WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "security mode=5  and notify APP\n");    //javi

            wmbus_link_handle_payload();
        #else   //Not support encryption
            WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Not support encryption!\n"); //javi
            WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "!!!!Inform user!!!!\n"); //javi

	        dump_byte(pt_back, pt_back_len);    //javi
        #endif
        }
        else{
        	if(pt_back_len == 0){
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "Receive empty packet\n");
            }
            else{
                WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "security mode=0  and notify APP\n"); //javi
                wmbus_link_handle_payload();
                //WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "@@inform user!!!!\n"); //javi
                //dump_raw("security mode 0", pt_back, pt_back_len);    //javi
            }
        }
    }
    else {  //not support other CI field yet
        WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "not support other CI field yet, Rx_STL_HDR.ci_field=0x%x, Rx_LTL_HDR.ci_field=0x%x\n", Rx_STL_HDR.ci_field, Rx_LTL_HDR.ci_field); //javi
        /* Inform user*/
        //dump_byte((uint8_t *)(&Rx_STL_HDR), Rx_DLL_HDR.len_field - sizeof(WMBUS_dll_header_t) + 1);
    }
}

void wmbus_link_clear_flow_control_setting(void){
    if(wmbus_params.wmbus_role == WMBUS_METER){
        wmbus_params.wmbus_primary = 1;
    }
    else{
        wmbus_params.wmbus_primary = 0;
    }
    wmbus_params.wmbus_FCB = 0;
    wmbus_params.wmbus_FCV = 0;
    wmbus_params.wmbus_ACD = 0;
    wmbus_params.wmbus_DFC = 0;
}

//This function is called by Meter
void wmbus_link_flow_control(void){
    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "%s\n", __func__); //javi
    //Check Meter buffer overflow
    if(wmbus_link_ring_buffer_is_full()){  //reception buffer overflow
        wmbus_params.wmbus_DFC = 1;
        wmbus_link_set_func_code(WMBUS_FUNCTION_NACK);
        return;
    }
    else{
        wmbus_params.wmbus_DFC = 0;
    }

    // Check more data or not
    if(wmbus_link_ring_buffer_is_empty()){  //more data
        wmbus_params.wmbus_ACD = 0;
    }
    else{
        //TODO: Mark this then confiure it for testing, so we should remove this mark in the future.
        wmbus_params.wmbus_ACD = 1;
    }

	WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "set DFC=%d, ACD=%d\n", wmbus_params.wmbus_DFC, wmbus_params.wmbus_ACD);//javi

    //Decide which type to response
    if((Rx_DLL_HDR.c_field.detailed.function_code == WMBUS_FUNCTION_SND_UD) && (Rx_DLL_HDR.c_field.detailed.fcv_dfc == 1)){
        wmbus_link_set_func_code(WMBUS_FUNCTION_ACK);
    }
    else{
        wmbus_link_set_func_code(WMBUS_FUNCTION_RSP_UD);
    }
}

void wmbus_link_set_conn_max(uint16_t max_conn, uint16_t max_tx_queue){
	wmbus_max_conn = max_conn;
	wmbus_max_tx_queue = max_tx_queue;
	return;
}

void wmbus_link_show_conn_max(void){
	printf("max_conn=%d, max_tx_queue=%d\n", wmbus_max_conn, wmbus_max_tx_queue);
	return;
}

void wmbus_link_set_state2WL(uint32_t id){
    //Should be replaced by whitelist
    if(wmbus_link_gw_find_WL_by_ID(id)){
        wmbus_whitelist_entry->sub_state = WMBUS_config.sub_state;
    }
}

void wmbus_link_get_state_from_WL(uint8_t *rx_buffer){
	if(wmbus_link_get_role() == WMBUS_GW){
		WMBUS_dll_header_t *dll_header = (WMBUS_dll_header_t *) rx_buffer;

        //Should be replaced by whitelist
        if(wmbus_link_gw_find_WL_by_ID(dll_header->address.dev_id)){
            WMBUS_config.sub_state = wmbus_whitelist_entry->sub_state;
        }
	}
	return;
}

void wmbus_link_show_state(void){
	printf("state=%d, sub_state=%d\n", WMBUS_config.state, WMBUS_config.sub_state);

	return;
}

void wmbus_link_gw_set_admission_ctrl_enabled(bool enable){
	wmbus_valid_en = enable;
}

bool wmbus_link_gw_is_admission_ctrl_enabled(void){
	return wmbus_valid_en;
}

void wmbus_link_set_meter_only_accept_gw(bool enable){
	wmbus_meter_only_accept_gw_packets = enable;
}

bool wmbus_link_get_meter_only_accept_gw(void){
	return wmbus_meter_only_accept_gw_packets;
}

void wmbus_link_set_verify_gw_id(uint32_t gw_id){
	wmbus_params.wmbus_varify_GW_id = gw_id;
}

uint32_t wmbus_link_get_verify_gw_id(void){
	return wmbus_params.wmbus_varify_GW_id;
}

bool wmbus_link_meter_check_packet_from_gw(uint8_t *rx_buffer){
	WMBUS_dll_header_t *dll_header = (WMBUS_dll_header_t *) rx_buffer;
    if(dll_header->address.dev_id == wmbus_params.wmbus_varify_GW_id){
        return 1;
	}
	else{
	    return 0;
	}
}

bool wmbus_link_gw_add_device2WL(WMBUS_whitelist_t *entry_p){
    if(wmbus_link_gw_find_WL_by_ID(entry_p->id)){
        printf("The device(0x%x) had existed\n", entry_p->id);
        return 0;
    }
 
    if(wmbus_whitelist_entry_num < WMBUS_WHITELIST_MAX_NUM){
        memcpy(&wmbus_whitelist[wmbus_whitelist_entry_num], entry_p, sizeof(WMBUS_whitelist_t));
        wmbus_whitelist_entry = &wmbus_whitelist[wmbus_whitelist_entry_num];

        wmbus_whitelist_entry_num ++;
    }
    else{
        printf("The whitelist had overflowed\n");
        return 0;
    }

    dump_buffer(wmbus_whitelist, wmbus_whitelist_entry_num * sizeof(WMBUS_whitelist_t));
    return 1;
}

bool wmbus_link_gw_remove_WL(uint32_t device_id) {
    for (uint16_t i = 0; i < wmbus_whitelist_entry_num; i++) {
        if(wmbus_whitelist[i].id == device_id) {
            // move the last element to the position that the device  just be removed
            if (i < wmbus_whitelist_entry_num - 1) {
                memcpy(&wmbus_whitelist[i], &wmbus_whitelist[wmbus_whitelist_entry_num - 1], sizeof(WMBUS_whitelist_t));
            }
            wmbus_whitelist_entry_num --;
            return 1;
        }
    }

    //can not find the device to remove
    return 0;
}

void wmbus_link_gw_whitelist_load(WMBUS_LINK_device_info_t *list_p, uint16_t count)
{
    if(count > WMBUS_WHITELIST_MAX_NUM){
        printf("count=%d can not be more than WMBUS_WHITELIST_MAX_NUM=%d\n", count, WMBUS_WHITELIST_MAX_NUM);
        return;
    }
    
    memset(wmbus_whitelist, 0, WMBUS_WHITELIST_MAX_NUM * sizeof(WMBUS_whitelist_t));
    //dump_buffer(wmbus_whitelist, count * sizeof(WMBUS_whitelist_t));

    //TODO: for loop to fill in random ACC
    for (uint16_t i = 0; i < count; i++) {
        wmbus_whitelist[i].id = list_p[i].id;
        memcpy(&wmbus_whitelist[i].manufacturer[0], &list_p[i].manufacturer[0], 3);
        wmbus_whitelist[i].version = list_p[i].version;
        wmbus_whitelist[i].devType = list_p[i].devType;

        //Security mode maybe can be configured by user
        wmbus_whitelist[i].tx_security_mode = 7;
        wmbus_whitelist[i].gw2meter_function_code = 0x03;

        wmbus_whitelist[i].gw2meter_access_number = rand_cmwc() & 0xff;
        wmbus_whitelist[i].gw2meter_access_number_tpl = rand_cmwc() & 0xff;
    }

    wmbus_whitelist_entry_num = count;
    //dump_buffer(wmbus_whitelist, count * sizeof(WMBUS_whitelist_t));
}

//bool wmbus_link_gw_whitelist_find_device(uint32_t dev_id, WMBUS_LINK_device_info_t *devInfo_p){
bool wmbus_link_gw_find_WL_by_ID(uint32_t dev_id){
    //If wmbus_whitelist_entry_num is too large, use binary search
    for (uint16_t i = 0; i < wmbus_whitelist_entry_num; i++) {
        if (wmbus_whitelist[i].id == dev_id) {
            wmbus_whitelist_entry = &wmbus_whitelist[i];
            //printf("find dev_id=0x%x\n", dev_id);  //javi.dbg
            return 1;
        }
    }
    //printf("not find dev_id=0x%x\n", dev_id); //javi.dbg
    return 0;
}

void wmbus_link_gw_connection_add_device(WMBUS_LINK_device_info_t *devInfo_p){
	/* Registration process */
	//check device exist or not
	//if yes, go ahead, else, back to standby
    WMBUS_Address dev_addr;
    dev_addr.dev_id = devInfo_p->id;
    dev_addr.manuf = WMBUSframe_Chars2MField(devInfo_p->manufacturer);
    dev_addr.version = devInfo_p->version;
    dev_addr.dev_type = devInfo_p->devType;

    wmbus_link_add_connection(&dev_addr);
}

bool wmbus_link_gw_connection_del_device(uint32_t device_id){
    return wmbus_link_remove_connection(device_id);
}

void wmbus_link_show_device_info(void){
	printf("current id=0x%x, manufacturer=%c%c%c, version=0x%x, device_type=0x%x\n", 
	wmbus_link_get_device_ID(), wmbus_params.wmbus_manuf[0], wmbus_params.wmbus_manuf[1], wmbus_params.wmbus_manuf[2], wmbus_link_get_version(), wmbus_link_get_device_type());
}

int32_t wmbus_link_set_device_info(WMBUS_LINK_device_info_t *devInfo_p){
	wmbus_link_set_device_ID(devInfo_p->id);
	wmbus_link_set_manfu(devInfo_p->manufacturer);
	wmbus_link_set_version(devInfo_p->version);
	wmbus_link_set_device_type(devInfo_p->devType);

	return WISE_SUCCESS;
}

int32_t wmbus_link_meter_write_payload(uint8_t *payload, uint16_t len){
    if(wmbus_link_ring_buffer_write(payload, len))
        return WISE_SUCCESS;
    else
        return WISE_FAIL;
}

int32_t wmbus_link_gw_write_payload(uint32_t targetID, uint8_t *payload, uint16_t len){
    wmbus_link_find_tx_queue_by_id(targetID);

    if(wmbus_link_ring_buffer_write(payload, len))
        return WISE_SUCCESS;
    else
        return WISE_FAIL;
}

void wmbus_link_read_payload(void){
    wmbus_link_dump_ring_buffer_data();
}

void wmbus_link_meter_start_session(void){
    WISE_DECLARE_CRITICAL;
    WISE_ENTER_CRITICAL();

	wmbus_link_fsm(WMBUS_DEC_TIMER);

    WISE_EXIT_CRITICAL();
}

#if DEBUG_BY_GPIO
void wmbus_link_init_dbg_GPIO(void){
            WISE_GPIO_CFG_T gpio_cfg[16] = {0};
        
            //configure GPIO index
            /*
            GPIO 0, 1 used for UART
            GPIO 5 used for Analogy
            GPIO 10, 14, 15 used for TCXO, SWDIO, SWDCLK as default
            */
            for (int i = 2; i < 16; i++) {
                if((i == 5) ||(i == 10) || (i == 14) || (i == 15)){
                    //printf("skip GPIO %d \n", i);
                    continue;
                }
                gpio_cfg[i].pin_idx   = i;
                gpio_cfg[i].mode      = MODE_GPIO;
                gpio_cfg[i].direction = GPIO_DIR_OUTPUT;
                gpio_cfg[i].int_en    = 0;
                gpio_cfg[i].int_type  = 0;
            }
        
            for (int i = 2; i < 16; i++) {
                if((i == 5) ||(i == 10) || (i == 14) || (i == 15)){
                    continue;
                }
        
                wise_gpio_cfg(&gpio_cfg[i]);
            }
        
#if 0
            printf("Toggling GPIO 5 times\n");
            for (int i = 2; i < 16; i++) {
                if((i == 5) ||(i == 10) || (i == 14) || (i == 15)){
                    continue;
                }
        
                for (int j = 0; j < 5; j++) {
                    wmbus_link_gpio_toggle(i);
                    wise_tick_delay_ms(100);
                }
            }
#endif

}
#endif

void wmbus_link_gpio_toggle(uint8_t pin_idx){
#if DEBUG_BY_GPIO
    wmbus_link_gpio_toggle(pin_idx);
#endif
}


void wmbus_link_start(void){
    //Init RF
    platform_rf_deinit();
    platform_wmbus_rf_init(wmbus_link_get_role(), wmbus_link_get_mode());

    if(wmbus_link_get_role() == WMBUS_METER){
#ifdef WMBUS_DEMO
        wmbus_link_set_access_number(0x88);  //javi. test
        wmbus_link_set_access_number_tpl(0xcc);  //javi. test

        wmbus_params.wmbus_varify_GW_id = 0x80000002;

        //test payload
        //uint8_t payload[3] = {0x99, 0x99, 0x99};
        //wmbus_link_meter_write_payload(payload, 3);
#endif
        //Trigger Meter to start new session when system boots up
        //wmbus_link_fsm(WMBUS_DEC_TIMER);
    }
    else{   //GW
#ifdef WMBUS_DEMO
        wmbus_link_set_access_number(0x11);  //javi.test
        wmbus_link_set_access_number_tpl(0x55);  //javi. test
#endif

        platform_rf_start_rx();

        //TODO: should not init conneciton table every time instead of triggering it by manually
        //How to store and keep connection_table
        wmbus_link_free_connection_table();
        wmbus_link_init_connection_table(wmbus_max_conn, wmbus_max_tx_queue, wmbus_max_buffer_len);

        //It is necessary to set function code before pre-encryption
        wmbus_link_set_func_code(WMBUS_FUNCTION_SND_UD);

//#ifdef WMBUS_DEMO
#if 0
        //test payload
        uint8_t payload[3] = {0x99, 0x99, 0x99};
#ifdef WMBUS_GW_PREENCRYPTION
        wmbus_link_GW_pre_encryption(0x80000001, payload, 3);
#else
        wmbus_link_gw_write_payload(0x80000001, payload, 3);
#endif
#endif
    }
}

extern wmbus_connection_table_t *table_p;

int32_t wmbus_link_init(void){
    wmbus_link_default_parameters();

    /* Remove init RF to command line "wm start" */
    //platform_wmbus_rf_init();

    /* Set access_number to random */
    //wmbus_link_set_access_number((uint8_t)(rand() % 256));
    //wmbus_link_set_access_number(rand_cmwc() & 0xff);

    wise_event_register_handler(CORE_EVT_MODULE_RADIO, WMBUS_TX_DONE, wmbus_link_fsm_translate);
    wise_event_register_handler(CORE_EVT_MODULE_RADIO, WMBUS_RX_DONE, wmbus_link_fsm_translate);
    wise_event_register_handler(CORE_EVT_MODULE_RADIO, WMBUS_RX_ERROR, wmbus_link_fsm_translate);
	wise_event_register_handler(CORE_EVT_MODULE_RADIO, WMBUS_RX_SYNC_WORD, wmbus_link_fsm_translate);

    wmbus_link_ring_buffer_init(wmbus_max_tx_queue, wmbus_max_buffer_len);

    wmbus_link_init_dbg_msg_buf(&wmbus_dbg_msg_buffer);

    WMBUS_DBG_MSG_PRINTF(WMBUS_DBG_MSG_INFO, "%s\n", __func__); //javi
    wmbus_link_dump_dbg_msg(&wmbus_dbg_msg_buffer);
    wmbus_link_clear_dbg_msg(&wmbus_dbg_msg_buffer);

    /* workaround set Rx 64 bytes */
    //platform_rf_set_max_frame_len(96);
    //platform_rf_set_max_frame_len(128);
    platform_rf_set_max_frame_len(160);

    //TODO: need add WMBUS_DEC_TIMER at bootup if it is Meter
    wmbus_link_fsm_init();
    wmbus_link_clear_flow_control_setting();
#if DEBUG_BY_GPIO
    wmbus_link_init_dbg_GPIO();
#endif

    return WISE_SUCCESS;
}

void wmbus_link_get_version_info(WMBUS_LINK_VER_T *verInfo)
{
    if(verInfo)
    {
#if (defined WMBUS_LINK_VER_MAJOR) && (defined WMBUS_LINK_VER_MINOR)
        verInfo->major = WMBUS_LINK_VER_MAJOR;
        verInfo->minor = WMBUS_LINK_VER_MINOR;
#else
        verInfo->major = 0;
        verInfo->minor = 0;
#endif
    }
}

