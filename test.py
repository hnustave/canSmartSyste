import serial
import csv
import datetime

SERIAL_PORT = 'COM19'  # 改成你的端口号
BAUD_RATE = 115200

ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)
csv_file = open('adc_data.csv', 'w', newline='')
writer = csv.writer(csv_file)
writer.writerow(['timestamp', 'adc', 'label'])

print("开始记录，按 Ctrl+C 停止...")
try:
    while True:
        line = ser.readline().decode().strip()
        if line:
            parts = line.split(',')
            if len(parts) == 2:
                ts = datetime.datetime.now().isoformat()
                writer.writerow([ts, int(parts[0]), int(parts[1])])
                print(f"记录: ADC={parts[0]}, Label={parts[1]}")
except KeyboardInterrupt:
    print("\n停止记录。")
    csv_file.close()
    ser.close()