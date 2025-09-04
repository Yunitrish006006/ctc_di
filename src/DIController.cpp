#include "DIController.h"

DIController::DIController() : currentState(0),
                               lastState(0),
                               stableState(0),
                               lastReadTime(0)
{

    // 初始化防彈跳時間陣列
    for (int i = 0; i < 12; i++)
    {
        debounceTime[i] = 0;
        debouncedState[i] = false;
    }
}

void DIController::begin()
{
    Serial.println("初始化 DI 控制器...");

    // 設定所有DI腳位為輸入，並啟用內部上拉電阻
    for (int i = 0; i < 12; i++)
    {
        pinMode(diPins[i], INPUT_PULLUP);
        Serial.printf("DI通道 %d 設定腳位 %d\n", i + 1, diPins[i]);
    }

    // 初始讀取
    readInputs();
    stableState = currentState;
    lastState = currentState;

    Serial.printf("DI控制器初始化完成，初始狀態: 0x%04X\n", currentState);
}

void DIController::readInputs()
{
    unsigned long now = millis();

    // 限制讀取頻率
    if (now - lastReadTime < DI_READ_INTERVAL)
    {
        return;
    }

    lastReadTime = now;
    uint16_t newState = 0;

    // 讀取所有通道
    for (int i = 0; i < 12; i++)
    {
        bool pinState = !digitalRead(diPins[i]); // 反相邏輯（低電平觸發）

        // 防彈跳處理
        if (pinState != debouncedState[i])
        {
            debounceTime[i] = now;
            debouncedState[i] = pinState;
        }

        // 檢查是否已穩定
        if (now - debounceTime[i] > DI_DEBOUNCE_TIME)
        {
            if (debouncedState[i])
            {
                newState |= (1 << i);
            }
        }
        else
        {
            // 使用上次穩定的狀態
            if (stableState & (1 << i))
            {
                newState |= (1 << i);
            }
        }
    }

    lastState = currentState;
    currentState = newState;
    stableState = newState;
}

bool DIController::getChannelState(uint8_t channel)
{
    if (channel < 1 || channel > 12)
    {
        return false;
    }
    return (currentState & (1 << (channel - 1))) != 0;
}

uint16_t DIController::getAllStates()
{
    return currentState;
}

bool DIController::hasStateChanged()
{
    return currentState != lastState;
}

uint16_t DIController::getChangedChannels()
{
    return currentState ^ lastState;
}

void DIController::clearChangedFlag()
{
    lastState = currentState;
}

void DIController::printStatus()
{
    Serial.println("========== DI 狀態報告 ==========");
    Serial.printf("目前狀態: 0x%04X (二進位: ", currentState);

    for (int i = 11; i >= 0; i--)
    {
        Serial.print((currentState & (1 << i)) ? "1" : "0");
        if (i == 8 || i == 4)
            Serial.print(" ");
    }
    Serial.println(")");

    Serial.println("各通道狀態:");
    for (int i = 0; i < 12; i++)
    {
        bool state = (currentState & (1 << i)) != 0;
        Serial.printf("  DI%02d (腳位%02d): %s\n",
                      i + 1, diPins[i], state ? "ON " : "OFF");
    }

    if (hasStateChanged())
    {
        uint16_t changed = getChangedChannels();
        Serial.printf("變化通道: 0x%04X\n", changed);
    }

    Serial.println("==============================");
}
