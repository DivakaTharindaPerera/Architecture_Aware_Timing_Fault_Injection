#include <Arduino.h>

int count = 0;
int fails = 0;
int num1 = 1;
int num2 = 2;
int expectedResult = 3;

void setup() {
    Serial.begin(9600);
    pinMode(13, OUTPUT);
}

void loop() {
  if(count < 100){
    trigger(true);

    // Effective area start
    delayMicroseconds(10);  
    int res = num1 + num2; // Simple XOR-based encryption
    trigger(false);
    //  Effective area end

    uint8_t hammingWeight = __builtin_popcount(res);

    if(res != expectedResult){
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