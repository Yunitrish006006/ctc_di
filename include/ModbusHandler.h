#ifndef MODBUS_HANDLER_H
#define MODBUS_HANDLER_H

#include <Arduino.h>
#include <ModbusServerRTU.h>
#include "config.h"

class ModbusHandler
{
private:
    ModbusServerRTU modbus;
    HardwareSerial *rs485Serial;

    // 資料暫存器
    uint16_t diRegister;     // DI狀態暫存器
    uint16_t statusRegister; // 系統狀態暫存器

    // 通訊統計
    unsigned long lastCommTime;
    uint32_t requestCount;
    uint32_t responseCount;
    uint32_t errorCount;

    // 靜態實例指標（用於回調函數）
    static ModbusHandler *instance;

public:
    ModbusHandler();

    // 初始化
    void begin();

    // 更新DI資料
    void updateDIData(uint16_t diStates);

    // 更新系統狀態
    void updateStatus(uint16_t status);

    // 處理Modbus請求
    void handleRequests();

    // 取得通訊統計
    uint32_t getRequestCount() { return requestCount; }
    uint32_t getResponseCount() { return responseCount; }
    uint32_t getErrorCount() { return errorCount; }

    // 檢查通訊狀態
    bool isCommActive();

    // 診斷功能
    void printCommStatus();

    // 取得暫存器值
    uint16_t getDIRegister() { return diRegister; }
    uint16_t getStatusRegister() { return statusRegister; }

private:
    // Modbus 回調函數
    static ModbusMessage readHoldingRegisters(ModbusMessage request);
};

#endif // MODBUS_HANDLER_H
