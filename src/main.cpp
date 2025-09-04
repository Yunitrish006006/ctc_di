#include <Arduino.h>
#include "DIController.h"
#include "ModbusHandler.h"
#include "config.h"

// 全域物件
DIController diController;
ModbusHandler modbusHandler;

// 狀態變數
unsigned long lastStatusUpdate = 0;
unsigned long lastDiagnostic = 0;
bool systemOK = true;

// 狀態指示燈控制
unsigned long lastLedBlink = 0;
bool ledState = false;

void setup()
{
    // 初始化串口監控
    Serial.begin(115200);
    delay(2000);

    Serial.println("==========================================");
    Serial.println("ESP32 DI板 替代方案");
    Serial.println("功能: 12路數位輸入 + Modbus RTU 通訊");
    Serial.println("版本: 1.0.0");
    Serial.println("==========================================");

    // 初始化狀態指示燈
    pinMode(LED_STATUS, OUTPUT);
    pinMode(LED_COMM, OUTPUT);
    digitalWrite(LED_STATUS, HIGH);
    digitalWrite(LED_COMM, LOW);

    // 初始化DI控制器
    diController.begin();

    // 初始化Modbus處理器
    modbusHandler.begin();

    Serial.println("系統初始化完成！");
    Serial.println("==========================================");

    // 初始狀態燈閃爍表示就緒
    for (int i = 0; i < 3; i++)
    {
        digitalWrite(LED_STATUS, LOW);
        delay(200);
        digitalWrite(LED_STATUS, HIGH);
        delay(200);
    }
}

void loop()
{
    unsigned long now = millis();

    // 讀取DI狀態
    diController.readInputs();

    // 處理Modbus通訊
    modbusHandler.handleRequests();

    // 狀態更新（每100ms）
    if (now - lastStatusUpdate >= 100)
    {
        lastStatusUpdate = now;

        // 更新DI資料到Modbus
        uint16_t diStates = diController.getAllStates();
        modbusHandler.updateDIData(diStates);

        // 更新系統狀態
        uint16_t systemStatus = SYS_STATUS_OK;
        if (modbusHandler.isCommActive())
        {
            systemStatus |= SYS_STATUS_COMM;
        }
        modbusHandler.updateStatus(systemStatus);

        // 控制通訊指示燈
        digitalWrite(LED_COMM, modbusHandler.isCommActive() ? HIGH : LOW);

        // 檢查狀態變化
        if (diController.hasStateChanged())
        {
            Serial.println("DI狀態發生變化:");
            uint16_t changed = diController.getChangedChannels();
            uint16_t current = diController.getAllStates();

            for (int i = 0; i < 12; i++)
            {
                if (changed & (1 << i))
                {
                    bool state = (current & (1 << i)) != 0;
                    Serial.printf("  DI%02d: %s\n", i + 1, state ? "ON" : "OFF");
                }
            }

            diController.clearChangedFlag();
        }
    }

    // 狀態指示燈閃爍
    if (now - lastLedBlink >= STATUS_LED_BLINK)
    {
        lastLedBlink = now;
        ledState = !ledState;
        digitalWrite(LED_STATUS, ledState ? HIGH : LOW);
    }

    // 診斷資訊輸出（每30秒）
    if (now - lastDiagnostic >= 30000)
    {
        lastDiagnostic = now;

        Serial.println("\n========== 系統診斷報告 ==========");
        Serial.printf("運行時間: %lu 秒\n", now / 1000);
        Serial.printf("記憶體使用: %d bytes\n", ESP.getFreeHeap());

        // DI狀態報告
        diController.printStatus();

        // Modbus通訊狀態報告
        modbusHandler.printCommStatus();

        Serial.println("===============================\n");
    }

    // 處理串口命令（簡單的調試介面）
    if (Serial.available())
    {
        String command = Serial.readStringUntil('\n');
        command.trim();

        if (command == "status")
        {
            diController.printStatus();
            modbusHandler.printCommStatus();
        }
        else if (command == "reset")
        {
            Serial.println("重新啟動系統...");
            ESP.restart();
        }
        else if (command == "help")
        {
            Serial.println("可用命令:");
            Serial.println("  status - 顯示系統狀態");
            Serial.println("  reset  - 重新啟動系統");
            Serial.println("  help   - 顯示此說明");
        }
        else
        {
            Serial.println("未知命令，輸入 'help' 查看可用命令");
        }
    }

    // 小延遲避免看門狗觸發
    delay(1);
}
