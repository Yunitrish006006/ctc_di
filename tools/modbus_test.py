"""
ESP32 DI板 Modbus RTU 測試工具
用於測試 ESP32 DI板的 Modbus 通訊功能
"""

import modbus_tk.modbus_rtu as modbus_rtu
import serial
import time
import sys

class ESP32_DI_Tester:
    def __init__(self, port='COM1', baudrate=9600, slave_id=1):
        """
        初始化測試工具
        
        Args:
            port: 串口號 (例: 'COM1', '/dev/ttyUSB0')
            baudrate: 波特率
            slave_id: Modbus 從站ID
        """
        self.port = port
        self.baudrate = baudrate
        self.slave_id = slave_id
        self.master = None
        
        # Modbus 暫存器地址
        self.DI_STATUS_ADDR = 0x0000
        self.SYSTEM_STATUS_ADDR = 0x0100
        
    def connect(self):
        """建立 Modbus RTU 連接"""
        try:
            # 建立串口連接
            serial_port = serial.Serial(
                port=self.port,
                baudrate=self.baudrate,
                bytesize=8,
                parity='N',
                stopbits=1,
                timeout=1.0
            )
            
            # 建立 Modbus Master
            self.master = modbus_rtu.RtuMaster(serial_port)
            self.master.set_timeout(2.0)
            self.master.set_verbose(True)
            
            print(f"已連接到 {self.port}, 波特率: {self.baudrate}")
            return True
            
        except Exception as e:
            print(f"連接失敗: {e}")
            return False
    
    def disconnect(self):
        """斷開連接"""
        if self.master:
            self.master._serial.close()
            print("已斷開連接")
    
    def read_di_status(self):
        """讀取 DI 狀態"""
        try:
            # 讀取保持暫存器 (功能碼 0x03)
            result = self.master.execute(
                self.slave_id, 
                modbus_tk.defines.READ_HOLDING_REGISTERS,
                self.DI_STATUS_ADDR, 
                1
            )
            
            di_status = result[0]
            return di_status
            
        except Exception as e:
            print(f"讀取 DI 狀態失敗: {e}")
            return None
    
    def read_system_status(self):
        """讀取系統狀態"""
        try:
            result = self.master.execute(
                self.slave_id,
                modbus_tk.defines.READ_HOLDING_REGISTERS,
                self.SYSTEM_STATUS_ADDR,
                1
            )
            
            sys_status = result[0]
            return sys_status
            
        except Exception as e:
            print(f"讀取系統狀態失敗: {e}")
            return None
    
    def print_di_status(self, di_status):
        """格式化輸出 DI 狀態"""
        if di_status is None:
            return
            
        print(f"DI 狀態: 0x{di_status:04X}")
        print("各通道狀態:")
        
        for i in range(12):
            bit_value = (di_status >> i) & 1
            status = "ON " if bit_value else "OFF"
            print(f"  DI{i+1:02d}: {status}")
    
    def print_system_status(self, sys_status):
        """格式化輸出系統狀態"""
        if sys_status is None:
            return
            
        print(f"系統狀態: 0x{sys_status:04X}")
        
        if sys_status & 0x01:
            print("  ✓ 系統正常")
        if sys_status & 0x02:
            print("  ⚠ 系統錯誤")
        if sys_status & 0x04:
            print("  📡 通訊活躍")
    
    def continuous_monitor(self, interval=1.0):
        """持續監控模式"""
        print(f"開始持續監控 (間隔: {interval}秒)")
        print("按 Ctrl+C 停止監控")
        
        try:
            while True:
                print("\n" + "="*50)
                print(f"時間: {time.strftime('%Y-%m-%d %H:%M:%S')}")
                
                # 讀取 DI 狀態
                di_status = self.read_di_status()
                self.print_di_status(di_status)
                
                print()
                
                # 讀取系統狀態
                sys_status = self.read_system_status()
                self.print_system_status(sys_status)
                
                time.sleep(interval)
                
        except KeyboardInterrupt:
            print("\n監控已停止")
    
    def single_test(self):
        """單次測試"""
        print("執行單次讀取測試...")
        
        # 讀取 DI 狀態
        print("\n1. 讀取 DI 狀態:")
        di_status = self.read_di_status()
        self.print_di_status(di_status)
        
        print("\n2. 讀取系統狀態:")
        sys_status = self.read_system_status()
        self.print_system_status(sys_status)

def main():
    """主程式"""
    print("ESP32 DI板 Modbus RTU 測試工具")
    print("="*40)
    
    # 設定參數 (根據實際情況修改)
    PORT = 'COM1'  # Windows: 'COM1', 'COM2' / Linux: '/dev/ttyUSB0'
    BAUDRATE = 9600
    SLAVE_ID = 1
    
    # 建立測試器
    tester = ESP32_DI_Tester(PORT, BAUDRATE, SLAVE_ID)
    
    # 建立連接
    if not tester.connect():
        sys.exit(1)
    
    try:
        while True:
            print("\n請選擇測試模式:")
            print("1. 單次測試")
            print("2. 持續監控")
            print("3. 修改連接參數")
            print("4. 退出")
            
            choice = input("\n請輸入選擇 (1-4): ").strip()
            
            if choice == '1':
                tester.single_test()
                
            elif choice == '2':
                interval = input("請輸入監控間隔 (秒, 預設1): ").strip()
                try:
                    interval = float(interval) if interval else 1.0
                except ValueError:
                    interval = 1.0
                    
                tester.continuous_monitor(interval)
                
            elif choice == '3':
                tester.disconnect()
                
                new_port = input(f"請輸入串口號 (目前: {PORT}): ").strip() or PORT
                new_baudrate = input(f"請輸入波特率 (目前: {BAUDRATE}): ").strip()
                new_slave_id = input(f"請輸入從站ID (目前: {SLAVE_ID}): ").strip()
                
                try:
                    new_baudrate = int(new_baudrate) if new_baudrate else BAUDRATE
                    new_slave_id = int(new_slave_id) if new_slave_id else SLAVE_ID
                except ValueError:
                    print("參數格式錯誤，使用原始設定")
                    new_baudrate = BAUDRATE
                    new_slave_id = SLAVE_ID
                
                tester = ESP32_DI_Tester(new_port, new_baudrate, new_slave_id)
                if not tester.connect():
                    print("重新連接失敗")
                
            elif choice == '4':
                break
                
            else:
                print("無效的選擇，請重新輸入")
    
    except KeyboardInterrupt:
        print("\n程式被使用者中斷")
    
    finally:
        tester.disconnect()
        print("測試程式結束")

if __name__ == "__main__":
    main()
