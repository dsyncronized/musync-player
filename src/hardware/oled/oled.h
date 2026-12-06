#pragma once

#include "ui/display/display.h"
#include <Adafruit_SSD1306.h>
#include <stdint.h>

constexpr uint8_t oled0ScreenWidth = 128;
constexpr uint8_t oled0ScreenHeight = 32;
constexpr int8_t OLED_RESET = -1;

extern Display display;
bool initializeOLED();
void drawRightAligned(const char *text, int y, int margin = 2);
