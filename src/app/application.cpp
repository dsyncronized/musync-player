#include "application.h"

#include "hardware/oled/oled.h"
#include "hardware/rotary/rotary.h"
#include "ui/interface/screenController.h"

#include <Arduino.h>

void applicationInitialize() {
  Serial.begin(115200);
  Serial.println("Starting music player...");

  initializeOLED();
  initializeRotaryEncoder();

  display.println("Initialized");
  display.display();
}

void applicationUpdate() {
  screenHandler();
  renderScreen();
}
