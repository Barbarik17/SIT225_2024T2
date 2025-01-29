
import serial
import random
import time

# Set the baud rate and serial port
baud_rate = 9600
serial_port = 'COM12'  # Update with your correct serial port

# Initialize the serial connection
arduino = serial.Serial(serial_port, baud_rate, timeout=5)

def log_event(message):
    """Logs events with a timestamp."""
    print(f"{time.strftime('%Y-%m-%d %H:%M:%S')} - {message}")

try:
    while True:
        # Step 1: Generate a random number between 5 and 50
        data_send = random.randint(2, 8)
        arduino.write(bytes(f"{data_send}\n", 'utf-8'))
        log_event(f"Send >>> {data_send}")

        # Step 2: Wait for and read the response from Arduino
        while arduino.in_waiting == 0:
            pass  # Wait until there's data in the serial buffer
        received_data = arduino.readline().decode("utf-8").strip()

        # Step 3: Log the received data (the random number sent back by Arduino)
        if received_data.isdigit():
            received_number = int(received_data)
            log_event(f"Recv <<< {received_number}")

            # Step 4: Sleep for the received number of seconds
            log_event(f"Sleeping for {received_number} seconds...")
            time.sleep(received_number)
            log_event("Sleep complete.")
        
except KeyboardInterrupt:
    log_event("Process interrupted by user.")
finally:
    arduino.close()
