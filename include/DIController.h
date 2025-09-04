#ifndef DI_CONTROLLER_H
#define DI_CONTROLLER_H

#include <Arduino.h>
#include "config.h"

class DIController
{
private:
    // DI腳位陣列
    const gpio_num_t diPins[12] = {
        DI_PIN_1, DI_PIN_2, DI_PIN_3, DI_PIN_4,
        DI_PIN_5, DI_PIN_6, DI_PIN_7, DI_PIN_8,
        DI_PIN_9, DI_PIN_10, DI_PIN_11, DI_PIN_12};

    // 狀態儲存
    uint16_t currentState; // 目前狀態
    uint16_t lastState;    // 上次狀態
    uint16_t stableState;  // 穩定狀態（防彈跳後）

    // 防彈跳相關
    unsigned long lastReadTime;
    unsigned long debounceTime[12];
    bool debouncedState[12];

public:
    DIController();

    // 初始化
    void begin();

    // 讀取所有DI狀態
    void readInputs();

    // 取得指定通道狀態
    bool getChannelState(uint8_t channel);

    // 取得所有通道狀態（位元組格式）
    uint16_t getAllStates();

    // 檢查是否有狀態變化
    bool hasStateChanged();

    // 取得變化的通道遮罩
    uint16_t getChangedChannels();

    // 重設變化標記
    void clearChangedFlag();

    // 診斷功能
    void printStatus();
};

#endif // DI_CONTROLLER_H
