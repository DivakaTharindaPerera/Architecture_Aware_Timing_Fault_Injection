#include <Arduino.h>

int count = 0;
int fails = 0;
uint8_t key = 0x5A;
uint8_t data = 0xC3;
uint8_t expectedResult = 0xDB;

void setup() {
    Serial.begin(9600);
    pinMode(13, OUTPUT);
}

void loop() {
  if(count < 100){
    trigger(true);

    // Effective area start
    delayMicroseconds(10);  
    uint8_t encrypted = data | key; // Simple XOR-based encryption
    trigger(false);
    //  Effective area end

    uint8_t hammingWeight = __builtin_popcount(encrypted);

    if(encrypted != expectedResult){
      fails++;
    }
 
    // Serial.println(encrypted, HEX);
    count++;
  }else{
    Serial.print("Failures: ");
    Serial.println(fails);
    Serial.print("Failure probability: ");
    Serial.println(fails / count * 100);
  }
    
  delay(1000);
}

void trigger(bool trigger){
  if(trigger) {
    digitalWrite(13, HIGH);
  }else{
    digitalWrite(13, LOW);
  }
}