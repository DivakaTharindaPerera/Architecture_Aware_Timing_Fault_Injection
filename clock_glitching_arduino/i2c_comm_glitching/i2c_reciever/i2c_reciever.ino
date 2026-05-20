#include <Wire.h>

int receivedValue;
unsigned long lastReceiveTime = 0;  // Store the time of the last message
unsigned long currentTime = 0;      // Store the current time
float timeDifference = 0; 
int count = 1;          // Store the time difference in seconds

void setup() {
  Wire.begin(8);  // Join I2C bus with address #8
  Wire.onReceive(receiveData);  // Register event handler for receiving
  Serial.begin(9600);  // Start Serial for debugging
}

void loop() {
  // Do nothing in the main loop
}

// Function that executes whenever data is received
void receiveData(int numBytes) {
  if (numBytes == 2) { // Expecting 2 bytes for a 10-bit number
    byte highByte = Wire.read(); // Read high byte
    byte lowByte = Wire.read();  // Read low byte

    // Reconstruct the 10-bit number
    receivedValue = (highByte << 8) | lowByte;

    // Debug: print the received value
    Serial.print("Received Value: ");
    Serial.println(receivedValue);
  }
}
