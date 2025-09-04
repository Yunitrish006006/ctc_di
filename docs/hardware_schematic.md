# ESP32 DI Board Schematic

```
ESP32 DI Board 接線圖

供電部分:
+12V ──┬── DC-DC Converter ── +5V ──┬── ESP32 VCC
       │                            │
       └── 外部設備供電               └── LED指示燈供電

數位輸入部分 (每個通道):
外部信號 ──┬── 光耦隔離 ──┬── ESP32 GPIO
          │            │
        GND ──────────GND

RS485 通訊:
A+ ───── MAX485 A ───── ESP32 GPIO32 (TX)
B- ───── MAX485 B ───── ESP32 GPIO33 (RX)  
DE ───── MAX485 DE ──── ESP32 GPIO2

腳位對應表:
DI1  = GPIO4     DI7  = GPIO21
DI2  = GPIO16    DI8  = GPIO22
DI3  = GPIO17    DI9  = GPIO23
DI4  = GPIO5     DI10 = GPIO25
DI5  = GPIO18    DI11 = GPIO26
DI6  = GPIO19    DI12 = GPIO27

狀態指示:
系統狀態LED = GPIO2
通訊狀態LED = GPIO15
```

## 元件清單

### 主要元件

- ESP32 DevKit (1個)
- 光耦隔離器 PC817 (12個)  
- RS485 轉換器 MAX485 (1個)
- DC-DC 降壓模組 (12V->5V)
- 狀態指示 LED (2個)
- 限流電阻 (若干)

### 連接器

- 12路DI輸入端子台
- RS485 A/B 端子台  
- 電源輸入端子台 (12V/5V/GND)

### 保護元件

- 瞬態抑制二極體 (TVS)
- 保險絲
- 濾波電容
