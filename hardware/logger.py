import serial
import time
import csv
from datetime import datetime
import os

PORT = 'COM3'  
BAUD = 9600
FILENAME = "sensor3re_data.csv"


start_time = time.time()


if not os.path.exists(FILENAME):
    with open(FILENAME, "w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow(["timestamp", "elapsed_seconds", "voltage", "current", "temperature", "estimated_soc"])


ser = serial.Serial(PORT, BAUD, timeout=1)
print("Logging started... Press Ctrl+C to stop.")

try:
    while True:
        line = ser.readline().decode().strip()
        
        if line.startswith("CSV:"):
            try:
                parts = line.replace("CSV:", "").strip().split(",")
                if len(parts) == 3:
                    voltage = float(parts[0])
                    current = float(parts[1])
                    temperature = float(parts[2])

                    timestamp = datetime.now().isoformat()
                    elapsed = round(time.time() - start_time, 2)
                    estimated_soc = round((voltage / 4.2) * 100, 2)

                    row = [timestamp, elapsed, voltage, current, temperature, estimated_soc]

                    with open(FILENAME, "a", newline="") as f:
                        writer = csv.writer(f)
                        writer.writerow(row)

                    print("CSV:", *row)
                else:
                    print("Bad CSV line:", line)
            except Exception as e:
                print("Error:", e)
        else:
            print("Ignored:", line)

except KeyboardInterrupt:
    ser.close()
    print("\nLogging stopped.")
