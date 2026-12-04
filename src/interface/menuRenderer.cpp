#include "menuRenderer.h"
#include "oled/oled.h"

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

void printMenu(const MenuEntry a[], int size) {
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
    display.setCursor(focused ? selectedIndent : indent, y);

    if (focused) {
      display.print("> ");
    }
    display.print(a[i].label);
    String value = getOptionValue(a[i]);

    if (value.length() > 0) {
      if (focused && currentScreen.editingOption) {
        value = "< " + value + " >";
      }
      drawRightAligned(value.c_str(), y, 2);
    }
  }
}
