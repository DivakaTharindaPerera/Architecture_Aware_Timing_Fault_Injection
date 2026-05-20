int numberToSend = 0; // integer to send

void setup() {
  Serial.begin(9600); // start serial communication at 9600 baud rate
}

void loop() {
  // Serial.write((byte *)&numberToSend, sizeof(numberToSend)); // send integer as binary
  // delay(1000); // delay to avoid flooding the serial monitor

  // //for booleans
  // bool valueToSend = true; // Set your boolean value to send

  // Serial.write(valueToSend); // Send the boolean value as a byte

  // delay(1000);

  // for numbers
  int valueToSend = 1; // Set your boolean value to send

  Serial.write(valueToSend); // Send the boolean value as a byte

  delay(1000);
}