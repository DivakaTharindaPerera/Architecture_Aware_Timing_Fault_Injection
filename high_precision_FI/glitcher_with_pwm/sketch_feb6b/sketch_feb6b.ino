#include "driver/mcpwm.h"

#define CLOCK_PIN 22  // Clock signal output
#define TRIGGER_PIN 4   // Input pin to enable/disable clock (signal from another Arduino)

void IRAM_ATTR triggerISR() {
  Serial.print("triggered...");
  Serial.println(digitalRead(TRIGGER_PIN));
  if(digitalRead(TRIGGER_PIN) == HIGH){
    mcpwm_gpio_init(MCPWM_UNIT_0, MCPWM0A, CLOCK_PIN);
    mcpwm_set_duty(MCPWM_UNIT_0, MCPWM_TIMER_0, MCPWM_OPR_A, random(40, 60));
  }else{
    digitalWrite(CLOCK_PIN, LOW);
  }
      
  // mcpwm_set_duty(MCPWM_UNIT_0, MCPWM_TIMER_0, MCPWM_OPR_A, random(40, 60));
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIGGER_PIN, INPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  digitalWrite(CLOCK_PIN, LOW);
    mcpwm_gpio_init(MCPWM_UNIT_0, MCPWM0A, CLOCK_PIN);

    attachInterrupt(digitalPinToInterrupt(TRIGGER_PIN), triggerISR, CHANGE);

    mcpwm_config_t pwm_config;
    pwm_config.frequency = 8000000;  // 8 MHz base frequency
    pwm_config.cmpr_a = random(40, 60);  // Random duty cycle (40%-60%)
    pwm_config.cmpr_b = random(40, 60);
    pwm_config.counter_mode = MCPWM_UP_DOWN_COUNTER;
    pwm_config.duty_mode = MCPWM_DUTY_MODE_0;

    mcpwm_init(MCPWM_UNIT_0, MCPWM_TIMER_0, &pwm_config);
}



void loop() {
      // Randomize duty cycle
}
