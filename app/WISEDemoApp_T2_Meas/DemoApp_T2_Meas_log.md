================================================================================
DemoApp_T2_Meas Change Log
Version : None
Date    : 2026-06-04
Base    : app/WISEDemoApp/src/demo_wmbus/demo_wmbus.c
Modified: app/WISEDemoApp_T2_Meas/src/demo_wmbus/demo_wmbus.c
Author  : Marc
================================================================================

Purpose
-------
此版本 (T2_Meas) 為 WMBus T2 模式量測專用版本，在原始 WISEDemoApp 基礎上加入
GPIO 訊號量測點、調整時序參數，並新增 _meter_power_saving_proc_T2() 以支援
Blocking polling 方式的 TX/RX 流程，方便以示波器量測各事件時間點。
------
[1] Timing Parameters (demo_wmbus.c)
  METER_REPORT_INTERVAL : 8000 ms  →  2000 ms   (加快回報頻率以利量測)
  METER_RESP_TIMEOUT    : 1000 ms  →   100 ms   (縮短 RX 等待時間)
  COLLECTOR_ACK_TIME    :    5 ms  →     2 ms
  
[2] New Definitions (demo_wmbus.c)
  新增 GPIO pin 定義:
    #define DEMO_GPIO_PIN_1   10
    #define DEMO_GPIO_PIN_2   11
    #define DEMO_GPIO_PIN_3    3
    #define DEMO_GPIO_PIN_4    4

  新增 GIO 功能列舉:
    typedef enum {
        GIO_FUN_TX_RX_EN      = 0,
        GIO_FUN_TX_DATA_START = 2,
        GIO_FUN_RX_SYNC_WORD  = 6,
    } GPIO_GIO_FUN;

[3] New Functions (demo_wmbus.c)
  [3-1] my_gpio_setup()
    - 初始化 GPIO PIN_1 ~ PIN_4
    - PIN_3: GIO function = GIO_FUN_TX_RX_EN   (MODE_PERI_2)
    - PIN_4: GIO function = GIO_FUN_TX_DATA_START (MODE_PERI_2)
    - 含 #if 0 保留的 debug bus 設定 (PIN_3 → ANCTL:19, PIN_4 → ANCTL:21)
    - 在 main() 初始化階段呼叫
  [3-2] my_io_set(uint8_t pin_idx, GPIO_STATUS status)
    - 封裝 wise_gpio_write()，PIN_2 保護不寫入
    - 各量測點統一透過此函式操作 GPIO
  [3-3] _meter_power_saving_proc_T2()
    - T2 模式專用主迴圈，取代原 wise_main_proc() + _setup_wmbus_demo_meter()
    - 使用 wise_wutmr_* 計時，Blocking polling 等待 TX/RX 完成
    - GPIO 量測點:
        PIN_1 HIGH : TX triggered
        PIN_1 LOW  : TX done / RX timeout / sleep
        PIN_2 HIGH : RX started (bi-direction mode)
        PIN_2 LOW  : RX frame received / RX timeout
    - 以 wise_tick_delay_ms() 取代 wise_system_sleep()
    - 條件編譯 ENABLE_METER_LOG 控制 log 輸出

[4] main() Changes (demo_wmbus.c)
  + 新增 my_gpio_setup() 呼叫 (初始化後立即執行)
  ~ _setup_wmbus_demo_meter() 改為 comment-out (改由 T2 迴圈直接驅動)
  ~ 主迴圈邏輯:
      原: while(1) { wise_main_proc(); }
      改: while(1) {
              if (wmbusRole == WMBUS_ROLE_OTHER)
                  wise_main_proc();          // Collector 仍走原流程
              else
                  _meter_power_saving_proc_T2();  // Meter 走 T2 量測流程
          }
[5] _meter_proc() Changes (demo_wmbus.c)
  E_MTR_STAT_IDLE → REPORTING:
    + my_io_set(PIN_1, 1)   // TX TRIG
  E_MTR_STAT_REPORTING → WAITING_RESP:
    + my_io_set(PIN_1, 1)   // RX TRIG
  E_MTR_STAT_WAITING_RESP timeout:
    + my_io_set(PIN_1, 0)   // RX TIMEOUT

[6] _wmbus_meter_report() Changes (demo_wmbus.c)
  + debug_print("frameLen=%d\n", frameLen)

[7] _meter_report_timer() Changes (demo_wmbus.c)
  + debug_print("WMbus tx trig\n")   (reportRequest 設定前)

[8] _collector_response() Changes (demo_wmbus.c)
  ~ wmbus_setup_null_frame() 改為 comment-out
  + frameLen 暫時 hardcode 為 10
  (量測期間簡化 Collector response，避免 frame 建立影響時序)

[9] Bug Fixes (demo_wmbus.c)
  ~ 修正 gpio_gio_cfg / gpio_cfg 在 my_gpio_setup() 中的 re-assignment 語法:
      原 (C syntax error): var = { .field = val, ... };
      改 (C99 compound literal): var = (TYPE){ .field = val, ... };

================================================================================
Changes (2026-06-11)
================================================================================

Files modified:
  - app/WISEDemoApp_T2_Meas/src/demo_wmbus/wmbus_helper.c
  - app/WISEDemoApp_T2_Meas/src/demo_wmbus/demo_wmbus.c

[1] wmbus_helper.c — setupSTLHeader() 修正 CI field 寫入
  Bug: `(void)ciField` 導致傳入的 CI 值被丟棄，stlHeader->ciField 永遠寫死
       為 WMBUS_CI_EN13757_3_APPLICATION_SHORT (0x7A)。
  Fix:
    - 移除 `(void)ciField`
    - stlHeader->ciField = ciField  (實際使用傳入值)
    - 函式簽名 void *payload → uint8_t *payload

  else 分支 (mode != 5) 新增行為:
    - memcpy((uint8_t*)(buffer+1), payload, payloadLength)
      → 將 payload 複製到 CI byte 之後 (CI=0x78 no-transport-layer 模式使用)
    - return 值改為條件式:
        ciField != 0 → return payloadLength + 1  (+1 for CI byte)
        ciField == 0 → return payloadLength

[2] wmbus_helper.c — wmbus_setup_tx_frame() 切換至 CI=0x78 模式
  原始 payload 建立路徑 (CI=0x7A + i32/i16 DIF/VIF records) 改以 #if 0 保留。
  新增 #else 分支 (CI=0x78, no transport layer):
    - 5-byte dummy payload: {0x0B, 0x13, 0x43, 0x65, 0x87}
    - 改用 payloadPtr[N] index 存取，修正原本 *payloadPtr++ 造成
      傳入 setupSTLHeader 的 pointer 偏移 5 bytes 的 bug
    - CI 使用 WMBUS_CI_EN13757_3_APPLICATION_NONE (0x78)
    - frameLength 計算只加 sizeof(WMBUS_dll_header_t)，不再加 sizeof(WMBUS_stl_header_t)
      (因為 0x78 no transport layer，只有 CI 1 byte 計入)
  frameLength 結構 (CI=0x78, no encrypt):
    DLL(10) + CI(1) + Payload(5) = 16 bytes
    OTA: Block1(12) + Block2(8) = 20 bytes

[3] demo_wmbus.c — radioWMbusEventCb() 調整
  ~ WISE_RADIO_EVT_RX_SYNC_WORD 處理整段改為 comment-out
    (frameSyncDetected 及 my_io_set(PIN_1,1) 暫時停用，避免干擾量測)

[4] demo_wmbus.c — _meter_power_saving_proc_T2() 調整
  Bug Fix:
    ~ while(!reportFinished) __nop() → __NOP()
      (GCC 不認識 IAR intrinsic __nop，改用 CMSIS portable 版本)

  Debug 輸出:
    + debug_print("tx%lu\n", ++reportCount)  (TX 完成後印出計數)
    + debug_print("received\n")              (frameReceived 時印出)

  RX loop GPIO 量測點調整:
    ~ my_io_set(DEMO_GPIO_PIN_2, 1) 由 timeout 條件外移入 timeout 觸發後
      (確保 PIN_2 只在真正 timeout 時才拉高，避免誤觸)

================================================================================
Changes (2026-06-17)
================================================================================

Files modified:
  - app/WISEDemoApp_T2_Meas/src/demo_wmbus/demo_wmbus.c

[1] 新增量測模式選擇 (demo_wmbus.c)
  新增 MEAS_TYPE define，可在 compile/runtime 切換量測情境:
    #define MEAS_T2        0  // 完整 T2 流程 (TX + RX + sleep)
    #define MEAS_TX_ONLY   1  // 只跑 TX，不開 RX
    #define MEAS_RX_ONLY   2  // 只開 RX，不 TX
    #define MEAS_SLP_ONLY  3  // 只跑 sleep
    #define MEAS_IDLE      4  // 空跑 (my_delay_ms + NOP)
    #define MEAS_TYPE      MEAS_T2  // 目前使用

  main() 主迴圈依 MEAS_TYPE 選擇路徑:
    MEAS_T2      → _meter_power_saving_proc_T2()
    MEAS_TX_ONLY → TX only loop
    MEAS_RX_ONLY → RX only loop
    MEAS_SLP_ONLY→ wise_system_sleep()
    default      → my_delay_ms() + NOP

[2] 新增 register 操作輔助函式 (demo_wmbus.c)
  my_reg_field_write_by_mask(regAddr, fieldMask, fieldVal)
    - 用 __builtin_ctz(fieldMask) 自動計算 shift 量
    - fieldVal 不需預先左移，由函式對齊到 mask 位置
    - RMW: regdat = (regdat & ~mask) | ((val << shift) & mask)

  my_reg_field_write_by_bits(regAddr, lsb, msb, fieldVal)
    - 由 lsb/msb 建立 fieldMask = ((1<<(msb-lsb+1))-1) << lsb
    - fieldVal 自動左移 lsb bits
    - 修正原版 (fieldVal & fieldMask) 未左移的 bug

[3] 新增 delay 輔助函式 (demo_wmbus.c)
  my_delay_ms(ms)
    - 使用 wise_wutmr_get_counter() polling 等待，取代 wise_tick_delay_ms()
    - 適合在不允許 sleep 的場合做精準 ms delay

  my_delay_1ms()
    - volatile busy-wait loop (for i < 3333)，固定約 1ms
    - 用於 RX 開窗前的 tight timing 插入點

[4] 新增 my_config() 佔位函式 (demo_wmbus.c)
  - 目前內容全為 #if 0 保留段
  - 包含 DCDC bypass (0x40011A14) 及 PMU_CONFIG_2 (0x40011A10) 暫存器設定
  - 在 main() 初始化階段呼叫，供後續啟用

[5] Timing 參數調整 (demo_wmbus.c)
  METER_REPORT_INTERVAL : 2000 ms → 3000 ms  (T2 mode)
                          15000 ms → 5000 ms  (PD mode)
  METER_RESP_TIMEOUT    :  100 ms →   17 ms  (緊縮 RX 等待窗)
  COLLECTOR_ACK_TIME    :    2 ms →    1 ms

[6] Radio 初始化調整 (demo_wmbus.c)
  + wise_radio_wmbus_set_max_frame_len(WMBUS_RADIO_INTF, 30)  (限制最大 frame 長度)
  ~ TX power: 127 → 27  (量測期間降功率)

[7] _meter_power_saving_proc_T2() 調整 (demo_wmbus.c)
  ~ RX 開窗前改用 my_delay_1ms() 取代 my_delay_ms(1)
  ~ sleep 改回 wise_system_sleep() 取代 wise_tick_delay_ms()

================================================================================
End of Log
================================================================================
