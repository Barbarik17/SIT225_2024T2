int x;  // Stores the received integer

void setup() {
  Serial.begin(9600);  // Initialize serial communication  
  pinMode(13, OUTPUT); // Set onboard LED pin (pin 13) as output  
}

void loop() {
  // Wait for incoming serial data from Python
  if (Serial.available()) {
    // Step 1: Read incoming integer from Python
    x = Serial.parseInt();  
    if (x > 0) {
      Serial.print("Received: ");
      Serial.println(x);

      // Step 2: Blink the LED x times with 1-second intervals
      for (int i = 0; i < x; i++) {
        digitalWrite(13, HIGH);  // Turn LED ON
        delay(1000);              // Wait for 1 second
        digitalWrite(13, LOW);   // Turn LED OFF
        delay(1000);              // Wait for 1 second
      }

      // Step 3: Generate and send a random number back (5 to 50)
      int randomValue = random(5, 51);
      Serial.print("Sending random number: ");
      Serial.println(randomValue);
      Serial.println(randomValue); // Send random number back

      // Step 4: Add 1 to the incoming integer and print result
      Serial.print("Incremented Value Sent: ");
      Serial.println(x + 1);

      // Push the response through serial
      Serial.flush();
    }
  }
}

 