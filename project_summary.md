# ESP32 DI板專案

這是一個使用 ESP32 來取代傳統 DI (數位輸入) 板子的專案，具備以下功能：

## 主要功能

- 12路數位輸入 (乾接點)
- Modbus RTU (RS485) 通訊
- 雙電源供應 (12V/5V)
- 狀態指示與診斷

## 專案結構

```
ctc_DI/
├── include/                 # 標頭檔
│   ├── config.h            # 系統配置
│   ├── DIController.h      # DI控制器
│   └── ModbusHandler.h     # Modbus處理器
├── src/                    # 原始碼
│   ├── main.cpp           # 主程式
│   ├── DIController.cpp   # DI控制器實作
│   └── ModbusHandler.cpp  # Modbus處理器實作
├── docs/                   # 文檔
│   └── hardware_schematic.md
├── tools/                  # 工具
│   └── modbus_test.py     # Modbus測試工具
├── platformio.ini         # PlatformIO配置
└── README.md              # 專案說明
```

## 快速開始

### 1. 安裝 PlatformIO

```bash
pip install platformio
```

### 2. 編譯與上傳

```bash
# 編譯
pio run

# 上傳到ESP32
pio run --target upload

# 開啟串口監控
pio device monitor
```

### 3. 測試 Modbus 通訊

```bash
# 安裝測試工具依賴
pip install modbus-tk pyserial

# 執行測試
python tools/modbus_test.py
```

## 硬體連接

詳細的硬體連接圖請參考 `docs/hardware_schematic.md`

## 技術規格

- **處理器**: ESP32
- **輸入通道**: 12路數位輸入
- **通訊介面**: RS485 (Modbus RTU)
- **電源**: 12V/5V DC
- **防護等級**: 光耦隔離

## 授權

MIT License
