#ifndef CONFIG_H
#define CONFIG_H

// ==================== 硬體腳位定義 ====================
// 12個數位輸入腳位
#define DI_PIN_1 GPIO_NUM_4
#define DI_PIN_2 GPIO_NUM_16
#define DI_PIN_3 GPIO_NUM_17
#define DI_PIN_4 GPIO_NUM_5
#define DI_PIN_5 GPIO_NUM_18
#define DI_PIN_6 GPIO_NUM_19
#define DI_PIN_7 GPIO_NUM_21
#define DI_PIN_8 GPIO_NUM_22
#define DI_PIN_9 GPIO_NUM_23
#define DI_PIN_10 GPIO_NUM_25
#define DI_PIN_11 GPIO_NUM_26
#define DI_PIN_12 GPIO_NUM_27

// RS485 通訊腳位
#define RS485_RX_PIN GPIO_NUM_33
#define RS485_TX_PIN GPIO_NUM_32
#define RS485_DE_PIN GPIO_NUM_2 // Driver Enable (控制收發方向)

// 狀態指示燈
#define LED_STATUS GPIO_NUM_2
#define LED_COMM GPIO_NUM_15

// ==================== Modbus 設定 ====================
#define MODBUS_SLAVE_ID 1    // 從站ID
#define MODBUS_BAUDRATE 9600 // 波特率
#define MODBUS_PARITY 'N'    // 奇偶校驗 (N=無, E=偶, O=奇)
#define MODBUS_STOP_BITS 1   // 停止位
#define MODBUS_DATA_BITS 8   // 數據位

// Modbus 暫存器地址
#define MODBUS_DI_START_ADDR 0x0000 // 數位輸入起始地址
#define MODBUS_STATUS_ADDR 0x0100   // 狀態暫存器地址

// ==================== 系統設定 ====================
#define DI_DEBOUNCE_TIME 50  // 防彈跳時間 (ms)
#define DI_READ_INTERVAL 10  // 讀取間隔 (ms)
#define STATUS_LED_BLINK 500 // 狀態燈閃爍間隔 (ms)

// 系統狀態定義
#define SYS_STATUS_OK 0x01
#define SYS_STATUS_ERROR 0x02
#define SYS_STATUS_COMM 0x04

#endif // CONFIG_H
