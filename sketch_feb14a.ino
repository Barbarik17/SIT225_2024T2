#include <Arduino.h>  
#include <Arduino_MPU6050.h>  

// Create an instance of the MPU6050  
MPU6050 mpu;  

void setup() {  
  Serial.begin(9600);  
  
  // Initialize the MPU6050 sensor  
  if (!mpu.begin()) {  
    Serial.println("Failed to initialize MPU6050!");  
    while (1);  
  }  

  // Set the range of the gyroscope  
  mpu.setGyroRange(MPU6050_RANGE_2000_DEG);  
  
  Serial.println("MPU6050 initialized successfully.");  
  Serial.println("Starting data collection...");  
}  

void loop() {  
  // Read gyroscope data  
  float gx, gy, gz;  
  mpu.getGyro(&gx, &gy, &gz);  

  // Output the data in CSV format  
  // Format: timestamp,x,y,z  
  unsigned long timestamp = millis(); // Get the current timestamp  
  Serial.print(timestamp);  
  Serial.print(","); // Separator  
  Serial.print(gx);  
  Serial.print(","); // Separator  
  Serial.print(gy);  
  Serial.print(","); // Separator  
  Serial.println(gz); // Use println to end the line  

  // Wait a short amount of time before the next reading  
  delay(100); // Adjust the delay as needed for your sampling rate  
}  
