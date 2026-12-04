#pragma once
#include <Adafruit_SSD1306.h>
#include <U8g2_for_Adafruit_GFX.h>

class Display : public Adafruit_SSD1306 {
public:
  using Adafruit_GFX::setFont;
  using Adafruit_SSD1306::Adafruit_SSD1306;

  template <typename... Args> bool begin(Args... args) {
    if (!Adafruit_SSD1306::begin(args...))
      return false;
    u8.begin(*this);
    setFont(u8g2_font_unifont_t_japanese1);
    setTextColor(SSD1306_WHITE);
    return true;
  }

  void setFont(const uint8_t *font) {
    u8.setFont(font);
    u8.setFontMode(1);

    u8.setCursor(textCursorX, textCursorY + u8.getFontAscent());
  }

  void setTextColor(uint16_t color) {
    Adafruit_SSD1306::setTextColor(color);
    u8.setForegroundColor(color);
  }

  void setCursor(int16_t x, int16_t y) {
    textCursorX = x;
    textCursorY = y;

    u8.setCursor(x, y + u8.getFontAscent());
  }

  size_t write(uint8_t c) override {
    if (c == '\n') {
      textCursorX = 0;
      textCursorY += getTextHeight() + 1;

      u8.setCursor(textCursorX, textCursorY + u8.getFontAscent());
    } else if (c != '\r') {
      u8.write(c);
    }

    return 1;
  }

  uint16_t getTextWidth(const char *text) { return u8.getUTF8Width(text); }

  uint16_t getTextHeight() { return u8.getFontAscent() - u8.getFontDescent(); }

private:
  U8G2_FOR_ADAFRUIT_GFX u8;
  int16_t textCursorX = 0;
  int16_t textCursorY = 0;
};
