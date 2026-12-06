#include "oled.h"

#include "config/config.h"

#include <Adafruit_SSD1306.h>
#include <Wire.h>

Display display(oled0ScreenWidth, oled0ScreenHeight, &Wire, OLED_RESET);

bool initializeOLED() {
  Wire.begin(oled0PinSDA, oled0PinSCL);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    return false;
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.display();
  return true;
}

void drawRightAligned(const char *text, int y, int margin) {
  int16_t x1, y1;
  uint16_t textWidth, textHeight;

  textWidth = display.getTextWidth(text);

  int x = oled0ScreenWidth - (x1 + textWidth) - margin;

  display.setCursor(x, y);
  display.print(text);
}
