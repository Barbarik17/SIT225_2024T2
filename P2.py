import serial
import time
import os


# Define parameters
port = "COM15"  # Change if necessary
baud_rate = 9600
filename = "dht_sensor_data.csv"

# Initialize serial connection
try:
    ser = serial.Serial(port, baud_rate, timeout=1)
    print(f"Connected to {port} successfully!")
except serial.SerialException:
    print(f"Error: Could not connect to {port}. Check your Arduino connection.")
    exit()

# Ensure data file exists or create a new one with headers
if not os.path.isfile(filename):
    with open(filename, "w") as f:
        f.write("timestamp,humidity,temperature\n")

try:
    while True:
        # Read and decode data from the serial port
        data = ser.readline().decode().strip()
        if data:
            # Get current timestamp in desired format
            timestamp = time.strftime("%Y-%m-%d, %H:%M:%S")

            # Write timestamp and sensor data to CSV
            with open(filename, "a") as f:
                f.write(f"{timestamp},{data}\n")
            print(f"{timestamp},{data}")
except KeyboardInterrupt:
    print("\nData collection stopped.")
finally:
    ser.close()
