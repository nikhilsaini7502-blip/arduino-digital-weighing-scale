/*
 * Project: Arduino-Based Digital Weighing Scale | Embedded Systems Project
 * Author: Nikhileshwar
 * Description: Digital weighing scale built using an Arduino, HX711 Load Cell
 *              Amplifier, SSD1306 128x64 I2C OLED Display, and a push-button
 *              for taring (zeroing) the scale.
 */

#include "HX711.h"
#include <U8g2lib.h>
#include <Wire.h>

// Pin Definitions
#define DT 3
#define SCK 2
#define BUTTON 4

HX711 scale;

// OLED Display (SSD1306 128x64, Hardware I2C)
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0);

// Calibration factor (adjust based on your load cell)
float calibration_factor = -705;

void setup() {
  Serial.begin(9600);

  pinMode(BUTTON, INPUT_PULLUP);

  scale.begin(DT, SCK);
  scale.set_scale(calibration_factor);
  scale.tare();  // Reset scale to 0

  u8g2.begin();
}

void loop() {
  // Check Tare button press
  if (digitalRead(BUTTON) == LOW) {
    scale.tare();
    delay(500);
  }

  // Average of 20 readings for stable measurement
  float weight = scale.get_units(20);

  // Print reading to Serial Monitor
  Serial.print("Weight: ");
  Serial.println(weight);

  // Display reading on OLED
  u8g2.clearBuffer();

  u8g2.setFont(u8g2_font_6x12_tf);
  u8g2.drawStr(0, 15, "Weight:");

  u8g2.setFont(u8g2_font_logisoso16_tr);
  u8g2.setCursor(0, 45);
  u8g2.print(weight, 1);
  u8g2.print(" g");

  u8g2.sendBuffer();

  delay(200);
}