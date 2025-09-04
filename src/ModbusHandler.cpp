#include "ModbusHandler.h"

// 靜態實例指標
ModbusHandler *ModbusHandler::instance = nullptr;

ModbusHandler::ModbusHandler() : modbus(2000, RS485_DE_PIN), // 2000ms timeout, DE pin
                                 rs485Serial(&Serial2),
                                 diRegister(0),
                                 statusRegister(SYS_STATUS_OK),
                                 lastCommTime(0),
                                 requestCount(0),
                                 responseCount(0),
                                 errorCount(0)
{
    instance = this;
}

void ModbusHandler::begin()
{
    Serial.println("初始化 Modbus RTU...");

    // RS485 DE腳位在建構子中已設定，這裡不需要手動設定

    // 初始化串口
    rs485Serial->begin(MODBUS_BAUDRATE, SERIAL_8N1, RS485_RX_PIN, RS485_TX_PIN);

    // 初始化Modbus RTU Server
    modbus.begin(*rs485Serial);

    // 註冊 READ_HOLD_REGISTER (0x03) 回調函數
    modbus.registerWorker(MODBUS_SLAVE_ID, READ_HOLD_REGISTER, &readHoldingRegisters);

    Serial.printf("Modbus RTU 初始化完成\n");
    Serial.printf("  從站ID: %d\n", MODBUS_SLAVE_ID);
    Serial.printf("  波特率: %d\n", MODBUS_BAUDRATE);
    Serial.printf("  RX腳位: %d, TX腳位: %d, DE腳位: %d\n",
                  RS485_RX_PIN, RS485_TX_PIN, RS485_DE_PIN);
}

void ModbusHandler::updateDIData(uint16_t diStates)
{
    diRegister = diStates;
    // eModbus Server 會自動處理暫存器讀取
}

void ModbusHandler::updateStatus(uint16_t status)
{
    statusRegister = status;
    // eModbus Server 會自動處理暫存器讀取
}

void ModbusHandler::handleRequests()
{
    // eModbus Server 在背景自動處理請求
    // 我們只需要檢查連線狀態
    static unsigned long lastCheck = 0;
    unsigned long now = millis();

    if (now - lastCheck >= 100)
    { // 每100ms檢查一次
        lastCheck = now;
        // 這裡可以加入其他處理邏輯
        // 檢查是否有活動
        lastCommTime = now; // 暫時設定為有活動
    }
}

bool ModbusHandler::isCommActive()
{
    return (millis() - lastCommTime) < 5000; // 5秒內有通訊視為活躍
}

void ModbusHandler::printCommStatus()
{
    Serial.println("========== Modbus 通訊狀態 ==========");
    Serial.printf("從站ID: %d\n", MODBUS_SLAVE_ID);
    Serial.printf("請求次數: %lu\n", requestCount);
    Serial.printf("回應次數: %lu\n", responseCount);
    Serial.printf("錯誤次數: %lu\n", errorCount);
    Serial.printf("最後通訊時間: %lu ms前\n", millis() - lastCommTime);
    Serial.printf("通訊狀態: %s\n", isCommActive() ? "活躍" : "閒置");

    Serial.println("暫存器狀態:");
    Serial.printf("  DI狀態 (0x%04X): 0x%04X\n", MODBUS_DI_START_ADDR, diRegister);
    Serial.printf("  系統狀態 (0x%04X): 0x%04X\n", MODBUS_STATUS_ADDR, statusRegister);
    Serial.println("===================================");
}

// Modbus 回調函數實作 - 處理 READ_HOLD_REGISTER (0x03) 請求
ModbusMessage ModbusHandler::readHoldingRegisters(ModbusMessage request)
{
    uint16_t address;       // 請求的暫存器地址
    uint16_t words;         // 請求的暫存器數量
    ModbusMessage response; // 回應訊息

    // 解析請求
    request.get(2, address); // 起始地址 (2 bytes offset)
    request.get(4, words);   // 數量 (4 bytes offset)

    Serial.printf("Modbus請求: 地址=0x%04X, 數量=%d\n", address, words);

    // 更新統計資料
    if (instance)
    {
        instance->requestCount++;
        instance->lastCommTime = millis();
    }

    // 檢查地址和數量是否有效
    if (words == 0 || words > 125)
    {
        // 數量無效
        response.setError(request.getServerID(), request.getFunctionCode(), ILLEGAL_DATA_VALUE);
        if (instance)
            instance->errorCount++;
        return response;
    }

    // 檢查地址範圍
    bool addressValid = false;
    if (address == MODBUS_DI_START_ADDR && words == 1)
    {
        // DI狀態暫存器
        addressValid = true;
    }
    else if (address == MODBUS_STATUS_ADDR && words == 1)
    {
        // 系統狀態暫存器
        addressValid = true;
    }
    else if (address == MODBUS_DI_START_ADDR && words == 2)
    {
        // 讀取兩個連續暫存器 (DI + Status)
        addressValid = true;
    }

    if (!addressValid)
    {
        // 地址無效
        response.setError(request.getServerID(), request.getFunctionCode(), ILLEGAL_DATA_ADDRESS);
        if (instance)
            instance->errorCount++;
        return response;
    }

    // 建立正常回應
    response.add(request.getServerID(), request.getFunctionCode(), (uint8_t)(words * 2));

    // 填入資料
    for (uint16_t i = 0; i < words; i++)
    {
        uint16_t currentAddr = address + i;
        uint16_t value = 0;

        if (currentAddr == MODBUS_DI_START_ADDR)
        {
            // DI狀態暫存器
            value = instance ? instance->diRegister : 0;
            Serial.printf("回應DI狀態: 0x%04X\n", value);
        }
        else if (currentAddr == MODBUS_STATUS_ADDR)
        {
            // 系統狀態暫存器
            value = instance ? instance->statusRegister : SYS_STATUS_OK;
            Serial.printf("回應系統狀態: 0x%04X\n", value);
        }

        response.add(value);
    }

    // 更新回應統計
    if (instance)
    {
        instance->responseCount++;
    }

    Serial.printf("Modbus回應成功，共 %d 個暫存器\n", words);
    return response;
}
