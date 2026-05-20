#include "driver/i2s.h"

#define CLOCK_PIN 22
#define TRIGGER_PIN 4

i2s_config_t i2s_config;

void IRAM_ATTR triggerISR() {
  Serial.println("Triggered...");
  if (digitalRead(TRIGGER_PIN) == HIGH) {
        i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
        i2s_stop(I2S_NUM_0);

        // Assign I2S BCLK (Bit Clock) to the desired GPIO pin
        i2s_pin_config_t pin_config = {
            .bck_io_num = CLOCK_PIN,  // BCLK output on this pin
            .ws_io_num = -1,  // No Word Select (WS) needed
            .data_out_num = -1,  // No data output needed
            .data_in_num = -1  // No data input needed
        };

        i2s_set_pin(I2S_NUM_0, &pin_config);
        i2s_start(I2S_NUM_0);  // Enable 8 MHz clock output
    } else {
        i2s_stop(I2S_NUM_0);  // Disable clock output
    }
  }

void setup() {
  Serial.begin(9600);
  pinMode(TRIGGER_PIN, INPUT);  // Set the trigger pin as input

  attachInterrupt(digitalPinToInterrupt(TRIGGER_PIN), triggerISR, CHANGE);

    // I2S Configuration
    i2s_config = {
        .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),  // Master mode, Transmit only
        .sample_rate = 16000000,  // 16 MHz (BCLK runs at half, so we get 8 MHz)
        .bits_per_sample = I2S_BITS_PER_SAMPLE_8BIT,  // 8-bit sample size
        .channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT,  // Stereo format
        .communication_format = I2S_COMM_FORMAT_I2S,  // Standard I2S
        .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,  // Interrupt priority
        .dma_buf_count = 8,  // DMA buffer count
        .dma_buf_len = 64,  // DMA buffer length
        .use_apll = true  // Use APLL for stable clock
    };

    // Install I2S driver (but don't start it yet)
    // i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
    // i2s_stop(I2S_NUM_0);

    // // Assign I2S BCLK (Bit Clock) to the desired GPIO pin
    // i2s_pin_config_t pin_config = {
    //     .bck_io_num = CLOCK_PIN,  // BCLK output on this pin
    //     .ws_io_num = -1,  // No Word Select (WS) needed
    //     .data_out_num = -1,  // No data output needed
    //     .data_in_num = -1  // No data input needed
    // };

    // i2s_set_pin(I2S_NUM_0, &pin_config);
}

void loop() {
    // if (digitalRead(TRIGGER_PIN) == HIGH) {
    //     i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
    //     i2s_stop(I2S_NUM_0);

    //     // Assign I2S BCLK (Bit Clock) to the desired GPIO pin
    //     i2s_pin_config_t pin_config = {
    //         .bck_io_num = CLOCK_PIN,  // BCLK output on this pin
    //         .ws_io_num = -1,  // No Word Select (WS) needed
    //         .data_out_num = -1,  // No data output needed
    //         .data_in_num = -1  // No data input needed
    //     };

    //     i2s_set_pin(I2S_NUM_0, &pin_config);
    //     i2s_start(I2S_NUM_0);  // Enable 8 MHz clock output
    // } else {
    //     i2s_stop(I2S_NUM_0);  // Disable clock output
    // }
    // digitalWrite(22, LOW);
}
