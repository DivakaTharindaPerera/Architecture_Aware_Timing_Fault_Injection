int receivedNumber;

//for booleans
bool receivedValue;

void setup() {
  Serial.begin(9600); // start serial communication at 9600 baud rate
}

void loop() {
  // if (Serial.available() >= sizeof(receivedNumber)) { // wait until enough bytes are available
  //   Serial.readBytes((byte *)&receivedNumber, sizeof(receivedNumber)); // read binary data into integer
  //   Serial.print("Received number: ");
  //   Serial.println(receivedNumber); // display the received number
  // }

  // for booleans
  if (Serial.available() > 0) { // Check if data is available
    receivedValue = Serial.read(); // Read the incoming byte

    // Print the received value to the serial monitor
    Serial.print("Received Value: ");
    Serial.println(receivedValue);
  }
}