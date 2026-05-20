#include <SPI.h>

volatile byte receivedNumber;
volatile int recived = 0;


void setup() {
  // Set MISO as output (all others are automatically inputs)
  pinMode(MISO, OUTPUT);

  // Attach interrupt on SPI receive
  SPCR |= _BV(SPE);  // Enable SPI
  SPI.attachInterrupt();  // Enable SPI interrupt

  delay(10);

  // Initialize SPI as slave
  SPI.begin();

  Serial.begin(9600);
}

void loop() {
  if(recived){
    // Print the received number to the Serial Monitor
  Serial.print("Received: ");
  Serial.println(receivedNumber);
  // The main loop does nothing; data reception is handled in the ISR
  recived = 0;
  delay(5);
  }
  
}

// Interrupt service routine to handle SPI data reception
ISR(SPI_STC_vect) {
  // Read received data
  receivedNumber = SPDR;
  recived = 1;
  
}
