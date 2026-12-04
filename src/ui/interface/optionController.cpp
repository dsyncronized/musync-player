#include "menuRenderer.h"

void incrementOption(MenuEntry &entry) {
  switch (entry.optionType) {
  case OptionType::NUMERIC:
    entry.value = std::clamp(entry.value + entry.increment, entry.minValue,
                             entry.maxValue);
    break;

  case OptionType::STRING:
    entry.selectedOption = (entry.selectedOption + 1) % entry.optionCount;
    break;

  default:
    break;
  }
}

void decrementOption(MenuEntry &entry) {
  switch (entry.optionType) {
  case OptionType::NUMERIC:
    entry.value = std::clamp(entry.value - entry.increment, entry.minValue,
                             entry.maxValue);
    break;

  case OptionType::STRING:
    entry.selectedOption = (entry.selectedOption - 1) % entry.optionCount;
    break;

  default:
    break;
  }
}
