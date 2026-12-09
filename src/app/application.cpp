#include "application.h"

#include "hardware/oled/oled.h"
#include "hardware/rotary/rotary.h"
#include "hardware/storage/sdCard.h"
#include "library/database/database.h"
#include "ui/interface/screenController.h"

#include <Arduino.h>

template <typename Func> unsigned long measureProcessSpeed(Func func) {
  unsigned long start = micros();

  func();

  return micros() - start;
}

bool applicationInitialize() {
  Serial.begin(115200);
  Serial.println("Starting music player...");
  bool oledInitialized = false;
  bool rotaryInitialized = false;
  bool sdInitialized = false;
  bool dbInitialized = false;

  unsigned long oledTime =
      measureProcessSpeed([&]() { oledInitialized = initializeOLED(); });

  Serial.printf("OLED initialization took %lu ms\n", oledTime / 1000);
  if (!oledInitialized) {
    Serial.println("SSD1306 allocation failed");
    return false;
  } else {
    drawProgressScreen(25, "Initializing rotary encoder");
  }

  unsigned long rotaryTime = measureProcessSpeed(
      [&]() { rotaryInitialized = initializeRotaryEncoder(); });

  // is it even possible to fail this init? i mean, if the freertos somehow
  // breaks.. surely not right??? (foreshadowing)
  Serial.printf("Rotary encoder initialization took %lu ms\n",
                rotaryTime / 1000);
  if (!rotaryInitialized) {
    drawProgressScreen(
        25, "rotary encoder initialization failed! how did you do that");
    return false;
  } else {
    drawProgressScreen(50, "Initializing microSD card");
  }

  //  unsigned long sdTime =
  //      measureProcessSpeed([&]() { sdInitialized = initializeSD(); });
  //
  //  Serial.printf("microSD card initialization took %lu ms\n",
  //                sdTime / 1000);
  //  if (!sdInitialized) {
  //    drawProgressScreen(
  //        50, "microSD card initialization failed!");
  //    return false;
  //  } else {
  //    drawProgressScreen(75, "Initializing database");
  //  }

  unsigned long dbTime =
      measureProcessSpeed([&]() { dbInitialized = initializeDb(); });

  Serial.printf("Database initialization took %lu ms\n", rotaryTime / 1000);
  if (!dbInitialized) {
    drawProgressScreen(75, "Database error!");
    return false;
  } else {
    drawProgressScreen(100, "Done!");
  }
  return true;
}

void applicationUpdate() {
  serviceEmulatorInput();
  serviceRotaryButton();
  screenHandler();
  renderScreen();
}
