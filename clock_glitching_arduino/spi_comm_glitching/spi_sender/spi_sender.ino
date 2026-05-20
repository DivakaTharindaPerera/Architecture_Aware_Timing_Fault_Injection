#include <SPI.h>

int count = 0;

void setup() {
  // Set SS pin as output to control the slave
  pinMode(10, OUTPUT);
  // SPI.setClockDivider(SPI_CLOCK_DIV8);
  // Initialize the SPI bus as a master
  SPI.begin();
  Serial.begin(9600);
}

void loop() {
  // digitalWrite(10, LOW);  // Select the slave by pulling SS low

  byte numberToSend = count;  // Example number to send

  // Send the byte over SPI
  int rec = SPI.transfer(numberToSend);

  Serial.print("Sent: ");
  Serial.println(numberToSend);

  digitalWrite(10, HIGH);  // Deselect the slave by pulling SS high
  delayMicroseconds(100);
  digitalWrite(10, LOW);
  count++;
  delay(3000);  // Wait for 1 second before sending again
}
