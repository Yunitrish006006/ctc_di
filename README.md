# ESP32 DI板替代方案

這個專案使用 ESP32 來取代傳統的 DI (數位輸入) 板子，提供 12 路數位輸入和 Modbus RTU 通訊功能。

## 功能特色

### 硬體功能

- **12路數位輸入**: 支援乾接點輸入，內建防彈跳處理
- **雙電源供應**: 支援 12V 和 5V 供電系統
- **Modbus RTU**: 透過 RS485 介面提供標準 Modbus 通訊
- **狀態指示**: LED 指示系統運行和通訊狀態
- **隔離保護**: 輸入端具備光耦隔離保護

### 軟體功能

- **即時狀態監控**: 實時讀取所有 DI 通道狀態
- **防彈跳處理**: 軟體防彈跳確保輸入穩定性
- **Modbus 從站**: 標準 Modbus RTU 協定支援
- **診斷功能**: 完整的系統診斷和狀態報告
- **串口調試**: 支援串口命令進行系統調試

## 硬體連接

### ESP32 腳位分配

| 功能 | ESP32 腳位 | 說明 |
|------|------------|------|
| DI1-DI12 | GPIO4, 16, 17, 5, 18, 19, 21, 22, 23, 25, 26, 27 | 數位輸入通道 |
| RS485_RX | GPIO33 | RS485 接收 |
| RS485_TX | GPIO32 | RS485 發送 |
| RS485_DE | GPIO2 | RS485 方向控制 |
| LED_STATUS | GPIO2 | 系統狀態指示燈 |
| LED_COMM | GPIO15 | 通訊狀態指示燈 |

### 電源規格

- **輸入電壓**: 12V DC / 5V DC
- **功耗**: < 500mA @ 5V
- **隔離**: 輸入端光耦隔離

### 接線說明

```
DI 輸入接線:
┌─────────┐    ┌──────────┐
│ 外部設備 │────│ DI通道   │
│   GND   │────│   GND    │
└─────────┘    └──────────┘

RS485 接線:
A+ ────── RS485_A
B- ────── RS485_B
GND ───── GND
```

## 軟體架構

### 主要模組

1. **DIController**: DI 通道控制和狀態管理
2. **ModbusHandler**: Modbus RTU 通訊處理
3. **主程式**: 系統初始化和主循環控制

### Modbus 暫存器對應表

| 地址 | 功能 | 資料型態 | 說明 |
|------|------|----------|------|
| 0x0000 | DI狀態 | 16-bit | 位元0-11對應DI1-DI12 |
| 0x0100 | 系統狀態 | 16-bit | 系統運行狀態 |

### 狀態位元定義

```
DI狀態暫存器 (0x0000):
Bit 0  = DI1   Bit 6  = DI7
Bit 1  = DI2   Bit 7  = DI8  
Bit 2  = DI3   Bit 8  = DI9
Bit 3  = DI4   Bit 9  = DI10
Bit 4  = DI5   Bit 10 = DI11
Bit 5  = DI6   Bit 11 = DI12

系統狀態暫存器 (0x0100):
Bit 0 = 系統正常
Bit 1 = 系統錯誤  
Bit 2 = 通訊活躍
```

## 使用方法

### 1. 開發環境設置

```bash
# 安裝 PlatformIO
pip install platformio

# 編譯專案
pio run

# 上傳程式
pio run --target upload

# 開啟串口監控
pio device monitor
```

### 2. 系統配置

在 `include/config.h` 中可以調整以下參數：

- Modbus 從站ID
- 波特率設定
- 防彈跳時間
- 腳位分配

### 3. 調試命令

透過串口 (115200 baud) 可以使用以下命令：

- `status`: 顯示系統狀態
- `reset`: 重新啟動系統  
- `help`: 顯示命令說明

### 4. Modbus 通訊測試

```python
# Python 測試範例
import modbus_tk.modbus_rtu as modbus_rtu
import serial

# 建立連接
master = modbus_rtu.RtuMaster(serial.Serial('COM1', 9600))

# 讀取 DI 狀態
di_status = master.execute(1, 3, 0x0000, 1)[0]
print(f"DI Status: 0x{di_status:04X}")

# 讀取系統狀態  
sys_status = master.execute(1, 3, 0x0100, 1)[0]
print(f"System Status: 0x{sys_status:04X}")
```

## 系統監控

### LED 狀態指示

- **狀態燈 (GPIO2)**: 每500ms閃爍表示系統正常運行
- **通訊燈 (GPIO15)**: 有 Modbus 通訊時點亮

### 串口診斷

系統每30秒會自動輸出診斷報告，包含：

- 運行時間
- 記憶體使用狀況  
- DI 通道狀態
- Modbus 通訊統計

## 故障排除

### 常見問題

1. **DI 通道無法讀取**
   - 檢查接線是否正確
   - 確認輸入電壓是否足夠
   - 檢查防彈跳設定

2. **Modbus 通訊失敗**
   - 確認 RS485 接線 (A+/B-)
   - 檢查波特率設定
   - 驗證從站ID設定

3. **系統當機或重啟**
   - 檢查電源供應穩定性
   - 確認看門狗設定
   - 查看串口錯誤訊息

### 除錯技巧

- 使用串口監控查看系統狀態
- 檢查 LED 指示燈狀態
- 使用 Modbus 測試工具驗證通訊

## 版本歷史

- **v1.0.0**: 初版發布
  - 基本 DI 功能
  - Modbus RTU 支援
  - 狀態監控功能

## 授權協議

MIT License

## 技術支援

如有技術問題，請通過以下方式聯繫：

- Email: <support@example.com>
- GitHub Issues: [專案連結]
