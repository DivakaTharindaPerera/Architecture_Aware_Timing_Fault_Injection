#include <Wire.h>

void setup() {
  Wire.begin(); // Join I2C bus as master
  Serial.begin(9600);  // Start Serial for debugging
}

void loop() {
  // bool numberToSend = 1;  // Example number to send
  int ldrValue = analogRead(A0);
  Serial.println(ldrValue);
  
  Wire.beginTransmission(8);
  Wire.write(ldrValue >> 8); // Address of the slave
  Wire.write(ldrValue & 0xFF);  // Send the number
  Wire.endTransmission();  // Stop I2C transmission
  
  Serial.print("Sent: ");
  Serial.println(ldrValue & 0xFF);  // Print the sent number
  
  delay(100);  // Wait for 1 second before sending again
}
