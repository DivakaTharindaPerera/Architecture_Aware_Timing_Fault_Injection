#include<EEPROM.h>
void setup() {
    Serial.begin(9600);
    pinMode(13, OUTPUT);
}

void loop() {
    // // Test GPIO
    // digitalWrite(13, HIGH);
    // delay(1000);
    // digitalWrite(13, LOW);
    // delay(1000);

    // // Test ADC
    // int sensorValue = analogRead(A0);
    // Serial.print("ADC Value: ");
    // Serial.println(sensorValue);

    // // Test Timer by blinking an LED
    // for (int i = 0; i < 10; i++) {
    //     digitalWrite(13, HIGH);
    //     delay(100);
    //     digitalWrite(13, LOW);
    //     delay(100);
    // }

    // Test UART communication
    // Serial.println(25,BIN);
    Serial.print(1);
    Serial.print(1);
    Serial.print(0);
    Serial.print(0);
    Serial.print(1);
    Serial.println();


    // Test EEPROM
    // EEPROM.write(0, 42);
    // int val = EEPROM.read(0);
    // Serial.print("EEPROM Value: ");
    // Serial.println(val);

    delay(1000); // Wait 5 seconds before repeating
}
