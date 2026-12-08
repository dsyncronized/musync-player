#pragma once
#include <Adafruit_SSD1306.h>
#include <U8g2_for_Adafruit_GFX.h>
#ifdef UI_EMULATOR
#include <Arduino.h>
#endif

class Display : public Adafruit_SSD1306 {
private:
  U8G2_FOR_ADAFRUIT_GFX u8;
  int16_t textCursorX = 0;
  int16_t textCursorY = 0;
  bool textClipEnabled = false;
  int16_t textClipLeft = 0;
  int16_t textClipRight = 0;

public:
  using Adafruit_GFX::setFont;
  using Adafruit_SSD1306::Adafruit_SSD1306;

  void display() {
#ifdef UI_EMULATOR
    // Binary frame: sync, width, height, then the SSD1306 page buffer.
    Serial.write(static_cast<uint8_t>(0xFF));
    Serial.write(static_cast<uint8_t>(0x00));
    Serial.write(static_cast<uint8_t>(width()));
    Serial.write(static_cast<uint8_t>(height()));
    Serial.write(getBuffer(), static_cast<size_t>(width()) * height() / 8);
#else
    Adafruit_SSD1306::display();
#endif
  }

  struct ScrollData {
    int16_t offset = 0;

    uint32_t lastScrollUpdate = 0;
    uint32_t scrollPauseStart = 0;

    enum State { FORWARD, PAUSE_END, BACKWARD, PAUSE_START } state = FORWARD;

    String previousText;
  };

  ScrollData titleScroll;
  ScrollData artistScroll;
  ScrollData albumScroll;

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

  void drawPixel(int16_t x, int16_t y, uint16_t color) override {
    if (textClipEnabled && (x < textClipLeft || x >= textClipRight))
      return;
    Adafruit_SSD1306::drawPixel(x, y, color);
  }

  void drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color) override {
    if (textClipEnabled) {
      int32_t right = static_cast<int32_t>(x) + w;
      if (right <= textClipLeft || x >= textClipRight)
        return;
      if (x < textClipLeft) {
        w -= textClipLeft - x;
        x = textClipLeft;
      }
      if (right > textClipRight)
        w = textClipRight - x;
    }
    Adafruit_SSD1306::drawFastHLine(x, y, w, color);
  }

  void drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color) override {
    if (textClipEnabled && (x < textClipLeft || x >= textClipRight))
      return;
    Adafruit_SSD1306::drawFastVLine(x, y, h, color);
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

  int16_t getFontAscent() { return u8.getFontAscent(); }

  void renderScrollingText(const char *text, ScrollData &scroll, int16_t x,
                           int16_t y, int16_t constraint = 0,
                           const uint16_t *scrollSpeed = nullptr) {
    static constexpr uint16_t defaultScrollInterval = 10;
    static constexpr uint16_t scrollPause = 1200;
    const uint16_t scrollInterval =
        scrollSpeed ? *scrollSpeed : defaultScrollInterval;

    if (constraint <= 0) {
      constraint = width();
    }

    int16_t textWidth = getTextWidth(text);
    int16_t maxOffset = max(0, textWidth - constraint);

    // Reset when the text changes
    if (scroll.previousText != text) {
      scroll.previousText = text;
      scroll.offset = 0;
      scroll.state = ScrollData::PAUSE_START;
      scroll.scrollPauseStart = millis();
    }

    uint32_t now = millis();

    if (maxOffset == 0) {
      scroll.offset = 0;
      scroll.state = ScrollData::FORWARD;
    } else {
      switch (scroll.state) {
      case ScrollData::FORWARD:
        if (now - scroll.lastScrollUpdate >= scrollInterval) {
          scroll.lastScrollUpdate = now;
          scroll.offset++;

          if (scroll.offset >= maxOffset) {
            scroll.offset = maxOffset;
            scroll.state = ScrollData::PAUSE_END;
            scroll.scrollPauseStart = now;
          }
        }
        break;

      case ScrollData::PAUSE_END:
        if (now - scroll.scrollPauseStart >= scrollPause) {
          scroll.state = ScrollData::BACKWARD;
          scroll.lastScrollUpdate = now;
        }
        break;

      case ScrollData::PAUSE_START:
        if (now - scroll.scrollPauseStart >= scrollPause) {
          scroll.state = ScrollData::FORWARD;
          scroll.lastScrollUpdate = now;
        }
        break;

      case ScrollData::BACKWARD:
        if (now - scroll.lastScrollUpdate >= scrollInterval) {
          scroll.lastScrollUpdate = now;
          scroll.offset--;

          if (scroll.offset <= 0) {
            scroll.offset = 0;
            scroll.state = ScrollData::PAUSE_START;
            scroll.scrollPauseStart = now;
          }
        }
        break;
      }
    }

    textClipEnabled = true;
    textClipLeft = x;
    textClipRight = x + constraint;
    setCursor(x - scroll.offset, y);
    print(text);
    textClipEnabled = false;

    setCursor(x, y + getTextHeight() + 1);
  }
};
