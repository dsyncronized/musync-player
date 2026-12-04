#include "menuRenderer.h"

#include "hardware/oled/oled.h"

String getOptionValue(const MenuEntry &entry) {
  switch (entry.optionType) {
  case OptionType::NUMERIC:
    return String(entry.value);

  case OptionType::STRING:
    if (entry.options != nullptr && entry.optionCount > 0 &&
        entry.selectedOption < entry.optionCount) {
      return String(entry.options[entry.selectedOption]);
    }
    return "";

  default:
    return "";
  }
}

void printHeader(String label) {
  int indent = 0;
  int spacing = 0;
  uint16_t textHeight = getTextHeight();
  uint16_t letterWidth = display.getTextWidth(" ");
  Serial.println(spacing);

  display.drawBitmap(indent, spacing, epd_bitmap_leftArrow, 5, 7,
                     SSD1306_WHITE);
  display.setCursor(letterWidth * 2, spacing);
  display.setTextColor(SSD1306_WHITE);
  display.print(label);
  display.drawRect(0, textHeight - 1, oled0ScreenWidth, 1, SSD1306_WHITE);
}

void printMenu(MenuEntry a[], int size) {
  int indent = getPercentagePixelWidth(menuIndent);
  int selectedIndent = getPercentagePixelWidth(menuIndent + highlightedIndent);
  uint16_t fontHeight = getTextHeight();
  int spacing = fontHeight + getPercentagePixelHeight(menuSpacing);

  int lastVisibleIndex =
      min(currentScreen.firstVisibleIndex + visibleEntries, size);

  for (int i = currentScreen.firstVisibleIndex; i < lastVisibleIndex; i++) {
    int y =
        menuOffsetY + spacing + (i - currentScreen.firstVisibleIndex) * spacing;
    bool focused = i == currentScreen.selectedIndex;

    if (focused) {
      display.fillRect(0, y - selectionOffsetY, display.width(), spacing,
                       SSD1306_WHITE);
    }

    display.setTextColor(focused ? SSD1306_BLACK : SSD1306_WHITE);

    int labelX = focused ? selectedIndent : indent;

    if (focused) {
      display.setCursor(labelX, y);
      display.print("> ");

      labelX += display.getTextWidth("> ");
    }

    if (focused) {
      display.renderScrollingText(String(a[i].label), a[i].labelScroll, labelX,
                                  y, oled0ScreenWidth - labelX);
    } else {
      display.setCursor(labelX, y);
      display.print(a[i].label);
    }

    String value = getOptionValue(a[i]);

    if (value.length() > 0) {
      if (focused && currentScreen.editingOption) {
        value = "< " + value + " >";
      }
      drawRightAligned(value.c_str(), y, 2);
    }
  }
}
