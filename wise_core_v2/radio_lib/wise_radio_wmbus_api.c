#include <stdio.h>
#include "wise_radio_api.h"
#include "wise_radio_wmbus_api.h"
#include "util.h"
#include "hal_intf_radio.h"
#include "hal_intf_sys.h"

#include "wise_core.h"
#include "internal_radio_ctrl.h"
#include "wmbus_parameters.h"
#include "util_bitstream_codec.h"
#include "util_crc.h"
#include "util_debug_log.h"

//this compile flag is support by soc 9005
#ifdef CHIP_RADIO_HAS_W_MBUS  //javi

//#define _ENABLE_RF_CFG_DEBUG

#define WMBUS_INVALID                       (0xff)
#define WMBUS_CRC_TYPE                      CRC_TYPE_16_EN_13757
#define WMBUS_CRC_SEED                      (0)
#define WMBUS_FIRST_BLOCK_LEN               10
#define WMBUS_DATA_BLOCK_LEN                16

#define WMBUS_3OF6_ENC_LEN(len)             (((len) * 3 + 1) / 2)
#define WMBUS_MANCHESTER_ENC_LEN(len)       (len * 2)                                            

#ifdef CHIP_RADIO_HAS_W_MBUS_FAKE
#define WMBUS_TEST_FREQ                     922500000
#endif

typedef struct
{
    uint32_t dataRate;
    WISE_DATA_RATE_T wiseDR;
    uint32_t rxByteTimeUs;
} WMBUS_SUPPORT_DR_T;

typedef struct
{
    wmbus_mode_t mode;
    wmbus_role_t role;
    wmbus_frame_type_t frameType;
} WMBUS_WORKING_MODE_T;

enum
{
    ACTIVE_CFG_RX = 0,
    ACTIVE_CFG_TX = 1,
};

extern void _wmbus_set_init(int8_t intf_idx);
extern void _wmbus_set_deinit(int8_t intf_idx);
extern void _wmbus_set_mode(int8_t intf_idx, wmbus_mode_t mode);
extern void _wmbus_set_rx_validate_proc(RX_VALIDATE_PROC_T rxValidateProc);
extern void _wmbus_set_rx_sync_callback(RX_SYNC_CALLBACK_T rxSyncProc);
extern void _wmbus_set_tx_config(int8_t intf_idx, WISE_RADIO_CFG_T *cfg, WISE_RADIO_PKT_FMT_T *pkt_fmt);
extern void _wmbus_set_rx_config(int8_t intf_idx, WISE_RADIO_CFG_T *cfg, WISE_RADIO_PKT_FMT_T *pkt_fmt);

static void _wmbus_release_buffers();
static void _wmbus_fill_rf_config(const wmbus_mode_param_t* rfParam, 
                                    WISE_RADIO_CFG_T* m2oCfg, 
                                    WISE_RADIO_PKT_FMT_T* m2oFmt,
                                    WISE_RADIO_CFG_T* o2mCfg,
                                    WISE_RADIO_PKT_FMT_T* o2mFmt);

static uint16_t _wmbus_crc(const uint8_t *data, uint32_t len);

const wmbus_mode_t* _wmbus_get_supported_mode(uint8_t* modeNum);
//uint16_t _wmbus_gen_sync_pattern(wmbus_mode_t mode, uint8_t *buffer);
void _wmbus_validate_rx_data(RADIO_INTF_CFG_T *intf_cfg, uint8_t *pframe, WISE_RX_META_T *rx_meta, uint32_t status);
uint16_t _wmbus_rx_syncword_handler(RADIO_INTF_CFG_T *intf_cfg, uint8_t *pframe);
int8_t _wmbus_3of6_decode_frame_A(uint8_t* frame, uint8_t* outBuffer, uint16_t* outDataLen);
int8_t _wmbus_manchester_decode_frame_A(uint8_t* frame, uint8_t* outBuffer, uint16_t* outDataLen);
int8_t _wmbus_validate_frame_A(uint8_t* frame, uint16_t frameLen, uint16_t* outDataLen);

int8_t _wmbus_pack_tx_data(WISE_FRAME_CODEC_T codec, uint8_t *txData, uint16_t dataLen, uint8_t *outBuffer, uint16_t* outDataLen);
uint16_t _wmbus_estimate_frame_A_length(uint16_t dataLen);
uint16_t _wmbus_create_frame_A(uint8_t* frame, uint16_t dataLen, uint8_t* outBuffer);
uint16_t _wmbus_3of6_encode_frame(uint8_t* frame, uint16_t frameLen, uint8_t* outBuffer);

#ifdef _ENABLE_RF_CFG_DEBUG
static void _wmbus_debug_radio_cfg();
static void _wmbus_debug_cfg(WISE_RADIO_CFG_T* cfg, WISE_RADIO_PKT_FMT_T* fmt);
#endif

uint32_t _wmbus_get_rx_byte_time(WISE_DATA_RATE_T dataRate);

static WISE_RADIO_CFG_T* m2oRadioCfg = NULL;
static WISE_RADIO_CFG_T* o2mRadioCfg = NULL;
static WISE_RADIO_PKT_FMT_T* m2oPktFmt = NULL;
static WISE_RADIO_PKT_FMT_T* o2mPktFmt = NULL;
static WISE_RADIO_CFG_T* pMbusRxRadioCfg = NULL;
static WISE_RADIO_CFG_T* pMbusTxRadioCfg = NULL;
static WISE_RADIO_PKT_FMT_T* pMbusRxPktFmt = NULL;
static WISE_RADIO_PKT_FMT_T* pMbusTxPktFmt = NULL;

static WMBUS_WORKING_MODE_T workingMode = {WMBUS_INVALID, WMBUS_INVALID, WMBUS_FRAME_TYPE_A};
static uint8_t* wmbusTmpBuffer = NULL;
static uint8_t* wmbusCrcTable = NULL;
static int8_t activeConfig = -1;
static uint32_t rxByteTime = 0;


const WMBUS_SUPPORT_DR_T WMBUS_DATA_RATES[] =
{
    {4800,      E_DATA_RATE_4P8K,       3500},     //TBD
    {12500,     E_DATA_RATE_12P5K,      850},     //TBD
    {32768,     E_DATA_RATE_32P768K,    500},
    {50000,     E_DATA_RATE_50K,        210},   //TBD
    {100000,    E_DATA_RATE_100K,       100},
};

const wmbus_mode_t SUPPORTED_MODE[] = 
{
    WMBUS_MODE_T1, 
    WMBUS_MODE_T2, 
    WMBUS_MODE_S1, 
    WMBUS_MODE_S2,
    WMBUS_MODE_C1,
    WMBUS_MODE_C2,
    WMBUS_MODE_R2,
};

static uint16_t maxRxFrameLen = WMBUS_MAX_PKT_LEN;


int8_t wise_radio_wmbus_init(int8_t intf_idx)
{
    WISE_STATUS status = WISE_FAIL;

    _wmbus_release_buffers();

    workingMode.mode = WMBUS_INVALID;
    workingMode.role = WMBUS_INVALID;
    
    if (wise_radio_init(intf_idx) != WISE_SUCCESS) 
    {
        goto finish;
    }

    wmbusTmpBuffer = malloc(WMBUS_MAX_PKT_LEN);

    wmbusCrcTable = malloc(512);
    util_crc16_gen_table(WMBUS_CRC_TYPE, (uint16_t*)wmbusCrcTable);
    
    _wmbus_set_init(intf_idx);
    _wmbus_set_rx_validate_proc(_wmbus_validate_rx_data);
    _wmbus_set_rx_sync_callback(_wmbus_rx_syncword_handler);

    activeConfig = -1;
    
    //WISE_LOG_DBG("wmbus radio inited\n");

finish:
    return status;
}

uint32_t _wmbus_get_rx_byte_time(WISE_DATA_RATE_T dataRate)
{
    uint32_t time = 0;
    int i;
    
    for(i = 0; i < sizeof(WMBUS_DATA_RATES)/sizeof(WMBUS_SUPPORT_DR_T); i++)
    {
        if(dataRate == WMBUS_DATA_RATES[i].wiseDR)
        {
            time = WMBUS_DATA_RATES[i].rxByteTimeUs;
            break;
        }
    }

    return time;
};

int8_t wise_radio_wmbus_set_mode(int8_t intf_idx, wmbus_role_t mbusRole, wmbus_mode_t mbusMode)
{
    WISE_STATUS status = WISE_FAIL;
    const wmbus_mode_param_t* rfParam = NULL;
    int i;
    uint8_t modeSupported = 0;

    if(m2oRadioCfg || o2mRadioCfg)
    {
        WISE_LOG_ERR("wmbus mode already set\n");
        status = WISE_FAIL;
        goto finish;
    }

    for(i = 0; i < (sizeof(SUPPORTED_MODE)/sizeof(wmbus_mode_t)); i++)
    {
        if(mbusMode == SUPPORTED_MODE[i])
        {
            modeSupported = 1;
            break;
        }
    }

    if(!modeSupported)
    {
        WISE_LOG_ERR("wmbus mode is not supported yet.\n");
        status = WISE_FAIL;
        goto finish;
    }

    workingMode.mode = mbusMode;
    workingMode.role = mbusRole;
    workingMode.frameType = WMBUS_FRAME_TYPE_A;

    /*
    if(pMbusTxSync)
    {
        free(pMbusTxSync);
        pMbusTxSync = NULL;
    }
    pMbusTxSyncLen = 0;
    */
    
    rfParam = &radioWmbusCfg[mbusMode];
    
    m2oRadioCfg = (WISE_RADIO_CFG_T*)malloc(sizeof(WISE_RADIO_CFG_T));
    if(!m2oRadioCfg)
    {
        ASSERT_ALLOC_FAIL("m2oRadioCfg");
    }
    memset(m2oRadioCfg, 0, sizeof(WISE_RADIO_CFG_T));

    m2oPktFmt = (WISE_RADIO_PKT_FMT_T*)malloc(sizeof(WISE_RADIO_PKT_FMT_T));
    if(!m2oPktFmt)
    {
        ASSERT_ALLOC_FAIL("m2oPktFmt");
    }
    memset(m2oPktFmt, 0, sizeof(WISE_RADIO_PKT_FMT_T));
    
    if(rfParam->mode & MBUS_MODE_FLAG_O2M)
    {
        o2mRadioCfg = (WISE_RADIO_CFG_T*)malloc(sizeof(WISE_RADIO_CFG_T));
        if(!o2mRadioCfg)
        {
            ASSERT_ALLOC_FAIL("o2mRadioCfg");
        }
        memset(o2mRadioCfg, 0, sizeof(WISE_RADIO_CFG_T));

        o2mPktFmt = (WISE_RADIO_PKT_FMT_T*)malloc(sizeof(WISE_RADIO_PKT_FMT_T));
        if(!o2mPktFmt)
        {
            ASSERT_ALLOC_FAIL("o2mPktFmt");
        }
        memset(o2mPktFmt, 0, sizeof(WISE_RADIO_PKT_FMT_T));
    }

    _wmbus_fill_rf_config(rfParam, m2oRadioCfg, m2oPktFmt, o2mRadioCfg, o2mPktFmt);

    #if 0
    //deal with preamble and sync word
    switch(workingMode.mode)
    {
        case WMBUS_MODE_S1:
			if(m2oRadioCfg)
			{
				m2oRadioCfg->preamble_len = 3;
				m2oRadioCfg->preamble = 0x55;

				m2oRadioCfg->sync_word_len = 2;
				m2oRadioCfg->syncword =0x7696;
			}
		break;

        case WMBUS_MODE_S2:
			if(m2oRadioCfg)
			{
				m2oRadioCfg->preamble_len = 3;
				m2oRadioCfg->preamble = 0x55;
				
				m2oRadioCfg->sync_word_len = 2;
				m2oRadioCfg->syncword = 0x7696;

                //m2oRadioCfg->wmbus_mode = HAL_WMBUS_MODE_S;
			}
			
			if(o2mRadioCfg)
			{
				o2mRadioCfg->preamble_len = 3;
				o2mRadioCfg->preamble = 0x55;

				o2mRadioCfg->sync_word_len = 2;
				o2mRadioCfg->syncword = 0x7696;

                //o2mRadioCfg->wmbus_mode = HAL_WMBUS_MODE_S;
			}
		break;

        case WMBUS_MODE_T1:
        case WMBUS_MODE_T2:
            if(m2oRadioCfg)
            {
                m2oRadioCfg->preamble_len = 4;
                m2oRadioCfg->preamble = 0xAA;

                m2oRadioCfg->sync_word_len = 2;
                m2oRadioCfg->syncword = 0x543D; //comment from Raymond, syncword should be 0x543D
            }

            if(o2mRadioCfg)
            {
				o2mRadioCfg->preamble_len = 4;
				o2mRadioCfg->preamble = 0xAA;

				o2mRadioCfg->sync_word_len = 2;
				o2mRadioCfg->syncword = 0x7696;
            }
        break;
        
        case WMBUS_MODE_C1:
        case WMBUS_MODE_C2:
			if(m2oRadioCfg)
			{
				m2oRadioCfg->preamble_len = 4;
				m2oRadioCfg->preamble = 0x55;
				
				m2oRadioCfg->sync_word_len = 2;
				m2oRadioCfg->syncword = 0x54CD;

                //m2oRadioCfg->wmbus_mode = HAL_WMBUS_MODE_C;
			}
			
			if(o2mRadioCfg)
			{
				o2mRadioCfg->preamble_len = 4;
				o2mRadioCfg->preamble = 0x55;

				o2mRadioCfg->sync_word_len = 2;
				o2mRadioCfg->syncword = 0x54CD;

                //o2mRadioCfg->wmbus_mode = HAL_WMBUS_MODE_C;
			}
		break;
		
        case WMBUS_MODE_R2:
			if(m2oRadioCfg)
			{
				m2oRadioCfg->preamble_len = 9;
				m2oRadioCfg->preamble = 0x55;
				
				m2oRadioCfg->sync_word_len = 2;
				m2oRadioCfg->syncword = 0x7696;

                //m2oRadioCfg->wmbus_mode = HAL_WMBUS_MODE_R;
			}
			
			if(o2mRadioCfg)
			{
				o2mRadioCfg->preamble_len = 9;
				o2mRadioCfg->preamble = 0x55;

				o2mRadioCfg->sync_word_len = 2;
				o2mRadioCfg->syncword = 0x7696;

                //o2mRadioCfg->wmbus_mode = HAL_WMBUS_MODE_R;
			}
		break;

        case WMBUS_MODE_F2:
			if(m2oRadioCfg)
			{
				m2oRadioCfg->preamble_len = 10;
				m2oRadioCfg->preamble = 0x55;
				
				m2oRadioCfg->sync_word_len = 2;
				m2oRadioCfg->syncword = 0xF68D;

                //m2oRadioCfg->wmbus_mode = HAL_WMBUS_MODE_F;
			}
			
			if(o2mRadioCfg)
			{
				o2mRadioCfg->preamble_len = 10;
				o2mRadioCfg->preamble = 0x55;

				o2mRadioCfg->sync_word_len = 2;
				o2mRadioCfg->syncword = 0xF68D;

                //o2mRadioCfg->wmbus_mode = HAL_WMBUS_MODE_F;
			}
		break;

        default:
            WISE_LOG_ERR("Mbus mode %d not implemented yet.\n", workingMode.mode);
            goto finish;
        break;
     }
    #endif
    
    _wmbus_set_mode(intf_idx, workingMode.mode);

#ifdef _ENABLE_RF_CFG_DEBUG
    _wmbus_debug_radio_cfg();
#endif

    //use M2O config as default
    if(WISE_SUCCESS != wise_radio_config(intf_idx, m2oRadioCfg, m2oPktFmt))
    {
        WISE_LOG_ERR("Mbus radio config failed\n");
        goto finish;
    }

    if(workingMode.role == WMBUS_ROLE_METER)
    {
        pMbusRxRadioCfg = o2mRadioCfg;
        pMbusRxPktFmt = o2mPktFmt;
        pMbusTxRadioCfg = m2oRadioCfg;
        pMbusTxPktFmt = m2oPktFmt;
    }
    else
    {
        pMbusRxRadioCfg = m2oRadioCfg;
        pMbusRxPktFmt = m2oPktFmt;
        pMbusTxRadioCfg = o2mRadioCfg;
        pMbusTxPktFmt = o2mPktFmt;
    }

    if(pMbusRxRadioCfg)
    {
        rxByteTime = _wmbus_get_rx_byte_time(pMbusRxRadioCfg->data_rate);
        
#if ENABLE_RADIO_TRACE_LOG
        debug_print("dr=%d rxByteTime=%lu\n", (int)pMbusRxRadioCfg->data_rate, (unsigned long)rxByteTime);
#endif
    }

    status = WISE_SUCCESS;
    
finish:
    return status;
}

int8_t wise_radio_wmbus_set_max_frame_len(int8_t intf_idx, uint16_t maxLen)
{
    maxRxFrameLen = maxLen;
    if(pMbusRxPktFmt)
        pMbusRxPktFmt->max_pkt_length = maxRxFrameLen;
    
    return WISE_SUCCESS;
}


void wise_radio_wmbus_deinit(int8_t intf_idx)
{
    _wmbus_release_buffers();
}

int8_t wise_radio_mbus_rx_start(int8_t intf_idx, WISE_RADIO_RX_MODE_T rx_mode)
{
    if((intf_idx != 0) || ((m2oRadioCfg == NULL) && (m2oRadioCfg == NULL)))
        return WISE_FAIL;
    if((workingMode.mode == WMBUS_INVALID) || (workingMode.role == WMBUS_INVALID))
        return WISE_FAIL;
    //debug_print("mbus_rx_start1\n");	//marc
    if(pMbusRxRadioCfg == NULL)
    {
        WISE_LOG_ERR("WMBUS mode=%d role=%d not support rx\n", workingMode.mode, workingMode.role);
        return WISE_FAIL;
    }

    //debug_print("mbus_rx_start2\n");	//marc
    pMbusRxPktFmt->frame_format |= (FRAME_FMT_PREAMBLE_EN | FRAME_FMT_SYNCWORD_EN);
    pMbusRxPktFmt->max_pkt_length = maxRxFrameLen;
    
    _wmbus_set_rx_config(intf_idx, pMbusRxRadioCfg, pMbusRxPktFmt);

    activeConfig = ACTIVE_CFG_RX;
    wise_radio_set_rx_mode(intf_idx, rx_mode);

    //debug_print("wise_radio_rx_start\n");	//marc
    wise_radio_rx_start(intf_idx, 0);

    return WISE_SUCCESS;
}

void wise_radio_wmbus_rx_stop(int8_t intf_idx)
{
    wise_radio_rx_stop(intf_idx);
}

int8_t wise_radio_wmbus_tx_frame(int8_t intf_idx, uint8_t *pFrame, uint16_t length)
{
    uint16_t txLen = 0;
    uint16_t writeOffset = 0;

    if((intf_idx != 0) || ((m2oRadioCfg == NULL) && (m2oRadioCfg == NULL)))
        return WISE_FAIL;
    if((workingMode.mode == WMBUS_INVALID) || (workingMode.role == WMBUS_INVALID))
        return WISE_FAIL;
    
    if(pMbusTxRadioCfg == NULL)
    {
        WISE_LOG_ERR("WMBUS mode=%d role=%d not support tx\n", workingMode.mode, workingMode.role);
        return WISE_FAIL;
    }

#if ENABLE_RADIO_TRACE_LOG
    debug_print("[%s] len=%d\n", __FUNCTION__, length);
    dump_buffer(pFrame, length);
#endif

    memset(wmbusTmpBuffer, 0, WMBUS_MAX_PKT_LEN);

    //writeOffset = _wmbus_gen_sync_pattern(workingMode.mode, wmbusTmpBuffer);
    //memcpy(&wmbusTmpBuffer[0], &pMbusTxSync[0], pMbusTxSyncLen);
    //writeOffset = pMbusTxSyncLen;
    writeOffset = 0;
    
    _wmbus_pack_tx_data(pMbusTxPktFmt->frame_codec, pFrame, length, &wmbusTmpBuffer[writeOffset], &txLen);    
    txLen += writeOffset;
    
    //wmbusPktFmt.frame_format = 0; //SW handles everything
    pMbusTxPktFmt->frame_format &= ~(FRAME_FMT_PREAMBLE_EN | FRAME_FMT_SYNCWORD_EN);
    pMbusTxPktFmt->max_pkt_length = txLen;

    if(activeConfig != ACTIVE_CFG_TX)
    {
        _wmbus_set_tx_config(intf_idx, pMbusTxRadioCfg, pMbusTxPktFmt);
        activeConfig = ACTIVE_CFG_TX;
    }

    //debug_print("wmbus tx %d\n", txLen);
    //dump_buffer(wmbusTmpBuffer, txLen);
    
    wise_radio_tx_frame(intf_idx, 0, wmbusTmpBuffer, txLen);
    return WISE_SUCCESS;
}


//============== local functions ================
static uint16_t _wmbus_crc(const uint8_t *data, uint32_t len)
{
    return (~(util_crc16_calc(WMBUS_CRC_TYPE, (uint16_t*)wmbusCrcTable, (uint8_t*)data, len, WMBUS_CRC_SEED)) & 0xffff);
}

static void _wmbus_fill_rf_config(const wmbus_mode_param_t* rfParam, 
                                    WISE_RADIO_CFG_T* m2oCfg, 
                                    WISE_RADIO_PKT_FMT_T* m2oFmt,
                                    WISE_RADIO_CFG_T* o2mCfg,
                                    WISE_RADIO_PKT_FMT_T* o2mFmt)
{
    if(rfParam->m2o.modulation == WMBUS_MOD_FSK)
        m2oCfg->modulation = E_MOD_TYPE_FSK;
    else
        m2oCfg->modulation = E_MOD_TYPE_GFSK;

    m2oCfg->ch_freq_max = rfParam->m2o.freq_typ_hz;
    m2oCfg->ch_freq_min = rfParam->m2o.freq_typ_hz;
    m2oCfg->ch_spacing = 0;
    m2oCfg->deviation = rfParam->m2o.fsk_deviation_typ_hz;

    m2oCfg->data_rate = rfParam->m2o.data_rate;
    
    m2oCfg->syncword = rfParam->m2o.syncword;
    m2oCfg->sync_word_len = rfParam->m2o.syncword_len;
    m2oCfg->preamble = rfParam->m2o.preamble;
    m2oCfg->preamble_len = rfParam->m2o.preamble_len;

    memset(m2oFmt, 0, sizeof(WISE_RADIO_PKT_FMT_T));
    m2oFmt->pkt_type = PKT_FIXED_LENGTH;
    m2oFmt->frame_format = (FRAME_FMT_MSB_FIRST | FRAME_FMT_PREAMBLE_EN | FRAME_FMT_SYNCWORD_EN);
    m2oFmt->max_pkt_length = WMBUS_MAX_PKT_LEN;
    m2oFmt->frame_codec = rfParam->m2o.codec;

    if(o2mCfg)
    {
        if(rfParam->o2m.modulation == WMBUS_MOD_FSK)
            o2mCfg->modulation = E_MOD_TYPE_FSK;
        else
            o2mCfg->modulation = E_MOD_TYPE_GFSK;
        
        o2mCfg->ch_freq_max = rfParam->o2m.freq_typ_hz;
        o2mCfg->ch_freq_min = rfParam->o2m.freq_typ_hz;
        o2mCfg->ch_spacing = 0;
        o2mCfg->deviation = rfParam->o2m.fsk_deviation_typ_hz;

        o2mCfg->data_rate = rfParam->o2m.data_rate;
        
        o2mCfg->syncword = rfParam->o2m.syncword;
        o2mCfg->sync_word_len = rfParam->o2m.syncword_len;
        o2mCfg->preamble = rfParam->o2m.preamble;
        o2mCfg->preamble_len = rfParam->o2m.preamble_len;

        memset(o2mFmt, 0, sizeof(WISE_RADIO_PKT_FMT_T));
        o2mFmt->pkt_type = PKT_FIXED_LENGTH;
        o2mFmt->frame_format = (FRAME_FMT_MSB_FIRST | FRAME_FMT_PREAMBLE_EN | FRAME_FMT_SYNCWORD_EN);
        o2mFmt->max_pkt_length = WMBUS_MAX_PKT_LEN;
        o2mFmt->frame_codec = rfParam->o2m.codec;
    }
}

int8_t _wmbus_validate_frame_A(uint8_t* frame, uint16_t inFrameLen, uint16_t* outDataLen)
{
    uint8_t dataBlocks = 0, lastBlockSize = 0;
    uint16_t crcCalc = 0, crcCheck = 0;
    uint32_t readOffset = 0, writeOffset = 0;
    uint16_t frameLen = 0;
    int i;

#if ENABLE_RADIO_TRACE_LOG
    debug_print("[%s] frame A len=%d\n", __FUNCTION__, inFrameLen);
    dump_buffer(frame, inFrameLen);
#endif
    
    crcCalc = _wmbus_crc(&frame[0], WMBUS_FIRST_BLOCK_LEN);    
    crcCheck = LOAD_BE_16(&frame[WMBUS_FIRST_BLOCK_LEN]);
    if(crcCalc != crcCheck)
    {
        WISE_LOG_ERR("first block crc error crcCalc=%04x crcCheck=%04x\n", crcCalc, crcCheck);
        goto error_return;
    }

    frameLen = frame[0] + 1;
    dataBlocks = (frameLen - WMBUS_FIRST_BLOCK_LEN) / 16;
    lastBlockSize = (frameLen - WMBUS_FIRST_BLOCK_LEN) % 16;

    readOffset = WMBUS_FIRST_BLOCK_LEN + 2;    
    writeOffset = WMBUS_FIRST_BLOCK_LEN;
    for(i = 0; i < dataBlocks; i++)
    {
        crcCalc = _wmbus_crc(&frame[readOffset], WMBUS_DATA_BLOCK_LEN);
        crcCheck = LOAD_BE_16(&frame[readOffset + WMBUS_DATA_BLOCK_LEN]);
        if(crcCalc != crcCheck)
        {
            WISE_LOG_ERR("data block %d crc error\n", i);
            goto error_return;
        }
        
        //if(i < (dataBlocks - 1))
        {
            memcpy(&frame[writeOffset], &frame[readOffset], WMBUS_DATA_BLOCK_LEN);
            writeOffset += WMBUS_DATA_BLOCK_LEN;
        }

        readOffset += (WMBUS_DATA_BLOCK_LEN + 2);
    }

    if(lastBlockSize)
    {
        crcCalc = _wmbus_crc(&frame[readOffset], lastBlockSize);
        crcCheck = LOAD_BE_16(&frame[readOffset + lastBlockSize]);
        if(crcCalc != crcCheck)
        {
            WISE_LOG_ERR("last block crc error\n");
            goto error_return;
        }

        memcpy(&frame[writeOffset], &frame[readOffset], lastBlockSize);
    }

#if ENABLE_RADIO_TRACE_LOG
    debug_print("frame A decoded len=%d\n", frameLen);
    dump_buffer(frame, frameLen);
#endif

    *outDataLen = frameLen;
    
    return 1;
    
error_return:
    return 0;
}

uint16_t _wmbus_create_frame_A(uint8_t* frame, uint16_t dataLen, uint8_t* outBuffer)
{
    uint16_t readOffset = 0, writeOffset = 0;
    uint16_t crcCalc = 0;
    uint8_t dataBlocks = 0, lastBlockSize = 0;
    int i;

    dataBlocks = (dataLen - WMBUS_FIRST_BLOCK_LEN) / 16;
    lastBlockSize = (dataLen - WMBUS_FIRST_BLOCK_LEN) % 16;

    crcCalc = _wmbus_crc(&frame[readOffset], WMBUS_FIRST_BLOCK_LEN);
    memcpy(&outBuffer[writeOffset], &frame[readOffset], WMBUS_FIRST_BLOCK_LEN);
    PUT_BE_16(&outBuffer[writeOffset+WMBUS_FIRST_BLOCK_LEN], crcCalc);

    readOffset += WMBUS_FIRST_BLOCK_LEN;
    writeOffset += (WMBUS_FIRST_BLOCK_LEN + 2);

    for(i = 0; i < dataBlocks; i++)
    {
        crcCalc = _wmbus_crc(&frame[readOffset], WMBUS_DATA_BLOCK_LEN);
        memcpy(&outBuffer[writeOffset], &frame[readOffset], WMBUS_DATA_BLOCK_LEN);
        PUT_BE_16(&outBuffer[writeOffset+WMBUS_DATA_BLOCK_LEN], crcCalc);

        readOffset += WMBUS_DATA_BLOCK_LEN;
        writeOffset += (WMBUS_DATA_BLOCK_LEN + 2);
    }

    if(lastBlockSize)
    {
        crcCalc = _wmbus_crc(&frame[readOffset], lastBlockSize);
        memcpy(&outBuffer[writeOffset], &frame[readOffset], lastBlockSize);
        PUT_BE_16(&outBuffer[writeOffset+lastBlockSize], crcCalc);

        readOffset += lastBlockSize;
        writeOffset += (lastBlockSize + 2);
    }

    return writeOffset;
}

uint16_t _wmbus_3of6_encode_frame(uint8_t* frame, uint16_t frameLen, uint8_t* outBuffer)
{
    uint32_t encLen = 0;
    
    encLen = util_bitstream_encode(BS_TYPE_3_OF_6, frame, frameLen, outBuffer, &encLen);

    return (uint16_t)encLen;
}

uint16_t _wmbus_estimate_frame_A_length(uint16_t frameLen)
{
    uint8_t dataBlocks = 0, lastBlockSize = 0;
    uint16_t lengthA = 0;
    
    dataBlocks = (frameLen - WMBUS_FIRST_BLOCK_LEN) / 16;
    lastBlockSize = (frameLen - WMBUS_FIRST_BLOCK_LEN) % 16;

    lengthA = (WMBUS_FIRST_BLOCK_LEN + 2) + dataBlocks * (WMBUS_DATA_BLOCK_LEN + 2);
    if(lastBlockSize)
        lengthA += (lastBlockSize + 2);

    return lengthA;
}

int8_t _wmbus_3of6_decode_frame_A(uint8_t* pframe, uint8_t* outBuffer, uint16_t* outDataLen)
{
    int32_t decOutputLen = 0;
    uint16_t frameLen = 0;
    uint16_t encDataLen = 0;
    
    decOutputLen = util_bitstream_decode(BS_TYPE_3_OF_6, pframe, WMBUS_3OF6_ENC_LEN(1), outBuffer);
    if(decOutputLen != 1)
    {
        WISE_LOG_ERR("3of6 decode PHR failed\n");
        goto error_return;
    }

    frameLen = outBuffer[0] + 1;
    encDataLen = _wmbus_estimate_frame_A_length(frameLen);
    
    decOutputLen = util_bitstream_decode(BS_TYPE_3_OF_6, pframe, WMBUS_3OF6_ENC_LEN(encDataLen), outBuffer);
    if(decOutputLen != encDataLen)
    {
        WISE_LOG_ERR("3of6 decode frame failed\n");
        goto error_return;
    }
    
    *outDataLen = decOutputLen;
    return 1;

error_return:
    return 0;
}

int8_t _wmbus_manchester_decode_frame_A(uint8_t* pframe, uint8_t* outBuffer, uint16_t* outDataLen)
{
    int32_t decOutputLen = 0;
    uint16_t frameLen = 0;
    uint16_t encDataLen = 0;
    
    decOutputLen = util_bitstream_decode(BS_TYPE_MANCHESTER, pframe, WMBUS_MANCHESTER_ENC_LEN(1), outBuffer);
    if(decOutputLen != 1)
    {
        WISE_LOG_ERR("manchester decode PHR failed\n");
        goto error_return;
    }

    frameLen = outBuffer[0] + 1;
    encDataLen = _wmbus_estimate_frame_A_length(frameLen);
    
    decOutputLen = util_bitstream_decode(BS_TYPE_MANCHESTER, pframe, WMBUS_MANCHESTER_ENC_LEN(encDataLen), outBuffer);
    if(decOutputLen != encDataLen)
    {
        WISE_LOG_ERR("manchester decode frame failed\n");
        goto error_return;
    }

    *outDataLen = decOutputLen;

    //debug_print("Manchester dec %d\n", decOutputLen);
    //dump_buffer(outBuffer, decOutputLen);
    
    return 1;
    
error_return:
    return 0;
}

static void _wmbus_release_buffers()
{
    SAFE_RELEASE(m2oRadioCfg);
    SAFE_RELEASE(o2mRadioCfg);
    SAFE_RELEASE(m2oPktFmt);
    SAFE_RELEASE(o2mPktFmt);
    SAFE_RELEASE(wmbusTmpBuffer);
    SAFE_RELEASE(wmbusCrcTable);
}

// frame format A
// |---------|---------|---------|---------|---------|---------|---------|---------|---------|---------|
// | L-field | C-field | M-field | A-field | DLL CRC | blocks  |  CRC    |  ...    | block N |  CRC    |
// |  1 byte |  1 byte | 2 bytes | 6 bytes | 2 bytes |16 bytes | 2 bytes |         | n bytes | 2 bytes |
// |<---------  DLL header --------------->|         |<------- N-1 blocks -------->|<-- Last block --->|  
//
//
// frame format B
// |---------|---------|---------|---------|---------|---------|---------|---------|---------|---------|---------|
// | L-field | C-field | M-field | A-field |CI-field |ACC-field|STS-field| Conf    |Dec veri.|Payload  |  CRC    |
// |  1 byte |  1 byte | 2 bytes | 6 bytes | 1 byte  | 1 byte  | 1 byte  | 2 bytes | 2 bytes | 16*N-2  | 2 bytes |
// |<----------------------------------------------   bitstream codec   ---------------------------------------->|
//           |<------------------------------------   L-field  ------------------------------------------------->|
// |<----------------------------------------------   CRC   ------------------------------------------>|
//
// CRC polynomial: x^16 + x^13 + x^12 + x^11 + x^10 + x^8 + x^6 + x^5 + x^2 + 1
// CRC type: CRC_TYPE_16_EN_13757 0x3D65
// CRC init value: 0x0000
int8_t _wmbus_pack_tx_data(WISE_FRAME_CODEC_T codec, uint8_t *txData, uint16_t dataLen, uint8_t *outBuffer, uint16_t* outDataLen)
{
#define GUARD_LEN           8
#define PADDING_LEN         0
    uint16_t lengthA = 0;
    uint8_t* frameA = NULL;
    uint16_t encDataLen = 0;
    uint8_t postamble = 0;
    int i;
    
    lengthA = _wmbus_estimate_frame_A_length(dataLen);

    frameA = malloc(lengthA + GUARD_LEN);
    memset(frameA, 0, lengthA + GUARD_LEN);

    encDataLen = _wmbus_create_frame_A(txData, dataLen, frameA);
    if(encDataLen != lengthA)
    {
        WISE_LOG_ERR("bug? encDataLen=%d lengthA=%d\n", encDataLen, lengthA);
    }

#if ENABLE_RADIO_TRACE_LOG
    debug_print("[%s] frame A len=%d\n", __FUNCTION__, encDataLen);
    dump_buffer(frameA, encDataLen);
#endif

    switch(codec)
    {
        case E_FRAME_CODEC_NONE:
        break;
        
        case E_FRAME_CODEC_NRZ:
            memcpy(outBuffer, frameA, encDataLen);
        break;
        
        case E_FRAME_CODEC_MANCHESTER:
            encDataLen = util_bitstream_encode(BS_TYPE_MANCHESTER, frameA, encDataLen, outBuffer, NULL);
        break;
        
        case E_FRAME_CODEC_3OUTOF6:
            encDataLen = _wmbus_3of6_encode_frame(frameA, encDataLen, outBuffer);
        break;    
    }
    
    if(frameA[encDataLen] & 0x80)
        postamble = 0x55;
    else
        postamble = 0xaa;
    
    for(i = 0; i < PADDING_LEN; i++)
        outBuffer[encDataLen + i] = postamble;
    *outDataLen = encDataLen + PADDING_LEN;
    
    for(i = 0; i < encDataLen; i++)
    {
        outBuffer[i] = bit_reverse_8(outBuffer[i]);
    }

    if(frameA)
    {
        free(frameA);
    }
    
    return WISE_SUCCESS;
}

const wmbus_mode_t* _wmbus_get_supported_mode(uint8_t* modeNum)
{
    *modeNum = sizeof(SUPPORTED_MODE)/sizeof(wmbus_mode_t);
    return SUPPORTED_MODE;
}

RAM_TEXT uint16_t _wmbus_rx_syncword_handler(RADIO_INTF_CFG_T *intf_cfg, uint8_t *pframe)
{
    volatile uint8_t* pEncFrame = pframe;
    uint16_t phrEncLen = 0;
    uint8_t frameLen = 0;
    int32_t decResult = -1;
    int i;
    uint8_t phrCheckExtra = 2;
    uint8_t phrDecBuffer[4] = {0};
    uint8_t tempBuffer[4];

    //debug_print("m sync bt=%d\n", rxByteTime);
    
    if(intf_cfg->pkt_fmt.frame_codec == E_FRAME_CODEC_MANCHESTER)
        phrEncLen = 2; 
    else if(intf_cfg->pkt_fmt.frame_codec == E_FRAME_CODEC_3OUTOF6)
        phrEncLen = 2;
    else
        phrEncLen = 1;

    if(rxByteTime != 0)
    {
        hal_intf_sys_tick_delay_us(rxByteTime * (phrEncLen+phrCheckExtra) * 2);
    }
    else
    {
        while(pEncFrame[phrEncLen+phrCheckExtra] == 0)
        {
        }
    }

    for(i = 0; i < phrEncLen; i++)
        tempBuffer[i] = bit_reverse_8(pEncFrame[i]);
    
    if(intf_cfg->pkt_fmt.frame_codec == E_FRAME_CODEC_MANCHESTER)
    {
#if (CHIP_RADIO_FLEXIBLE_FMT_VERSION < 2)
        decResult = util_bitstream_decode(BS_TYPE_MANCHESTER, tempBuffer, phrEncLen, phrDecBuffer);

        if(decResult <= 0)
        {
            WISE_LOG_ERR("manchester dec frame len failed\n");

            frameLen = 0;
            goto finish;
        }
        
        frameLen = WMBUS_MANCHESTER_ENC_LEN(_wmbus_estimate_frame_A_length(phrDecBuffer[0]+1));
#else
        frameLen = _wmbus_estimate_frame_A_length(pframe[0]);
#endif
    }
    else if(intf_cfg->pkt_fmt.frame_codec == E_FRAME_CODEC_3OUTOF6)
    {
        decResult = util_bitstream_decode(BS_TYPE_3_OF_6, tempBuffer, phrEncLen, phrDecBuffer);
        if(decResult <= 0)
        {
            WISE_LOG_ERR("3of6 dec frame len failed\n");
            frameLen = 0;
            goto finish;
        }

        frameLen = WMBUS_3OF6_ENC_LEN(_wmbus_estimate_frame_A_length(phrDecBuffer[0]+1));
    }
    else
    {
        frameLen = pEncFrame[0];
        
    }

    if(frameLen >= maxRxFrameLen)
    {
        frameLen = 0;
        goto finish;
    }
    
    if(rxByteTime != 0)
    {
        uint32_t waitTime = rxByteTime * (frameLen + phrCheckExtra);
        
        hal_intf_sys_tick_delay_us(waitTime);
    }
    else
    {
        while(pEncFrame[frameLen+2] == 0)
        {
            if((pEncFrame[maxRxFrameLen-1] != 0) || (pEncFrame[maxRxFrameLen-2] != 0) || (pEncFrame[frameLen+3] != 0))
                break;
        };
    }
    
    frameLen += 2;
    
    //debug_print("sync frameLen=%02x\n", frameLen);
    //dump_buffer(pframe, frameLen);
finish:
    //debug_print("s-\n\n");
    return frameLen;
}

void _wmbus_validate_rx_data(RADIO_INTF_CFG_T *intf_cfg, uint8_t *pframe, WISE_RX_META_T *rx_meta, uint32_t status)
{
    uint16_t frameLen = 0;
    int8_t result = 0;

#if ENABLE_RADIO_TRACE_LOG
    debug_print("[%s] raw\n", __FUNCTION__);
    dump_buffer(pframe, 256);
#endif

    memset(wmbusTmpBuffer, 0, WMBUS_MAX_PKT_LEN);

    if (rx_meta->data_len > maxRxFrameLen)
    {
        WISE_LOG_ERR("rx len %d exceed max %d\n", rx_meta->data_len, maxRxFrameLen);
        rx_meta->valid = 0;
        return;
    }

#if (CHIP_RADIO_FLEXIBLE_FMT_VERSION < 2)
    int i;

    for(i = 0; i < rx_meta->data_len; i++)
    {
        pframe[i] = bit_reverse_8(pframe[i]);
    }

    switch(intf_cfg->pkt_fmt.frame_codec)
    {
        case E_FRAME_CODEC_NONE:
        break;
        
        case E_FRAME_CODEC_NRZ:
            
        break;
        
        case E_FRAME_CODEC_MANCHESTER:
            result = _wmbus_manchester_decode_frame_A(pframe, wmbusTmpBuffer, &frameLen);
        break;
        
        case E_FRAME_CODEC_3OUTOF6:
            if(workingMode.frameType == WMBUS_FRAME_TYPE_A)
                result = _wmbus_3of6_decode_frame_A(pframe, wmbusTmpBuffer, &frameLen);
            else
            {
                WISE_LOG_ERR("frame format B not supported yet.\n");
            }
        break;
    }

    if(result == 1)
    {
        if(workingMode.frameType == WMBUS_FRAME_TYPE_A)
            result = _wmbus_validate_frame_A(wmbusTmpBuffer, frameLen, &frameLen);
        else
        {
            
        }
        
        if(result == 1)
        {
            memcpy(pframe, wmbusTmpBuffer, frameLen);
            rx_meta->data_len = frameLen;
            rx_meta->valid = 1;
        }
        else
            rx_meta->valid = 0;
        //debug_print("output frame len=%d\n", frameLen);
        //dump_buffer(wmbusTmpBuffer, frameLen);
    }   
#else
    if(workingMode.frameType == WMBUS_FRAME_TYPE_A)
    {
        result = _wmbus_validate_frame_A(pframe, frameLen, &frameLen);
    }
    else
    {
        
    }
    
    if(result == 1)
    {
        rx_meta->data_len = frameLen;
        rx_meta->valid = 1;
    }
    else
        rx_meta->valid = 0;
#endif

    
}

#endif



