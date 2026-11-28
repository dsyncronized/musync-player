#include "oled/oled.h"
#include "rotary/rotary.h"
#include "interface/screenController.h"
#include <Adafruit_GFX.h>
#include <Arduino.h>


void setup() {
  initializeOLED();
  initializeRotaryEncoder();

  Serial.begin(115200);
  Serial.println("start");

  display.println("initialized");
  display.display();
}

void loop() {
  static int lastCounter = 0;

  if (counter != lastCounter) {
    Serial.println(counter);
    lastCounter = counter;
  }
  screenHandler();
  renderScreen();
}
