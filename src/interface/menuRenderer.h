#pragma once
#include "screenController.h"
#include <Arduino.h>

enum class OptionType { NONE, NUMERIC, STRING };

struct MenuEntry {
  const char *label;
  Screens::Screen destination = Screens::NONE;

  OptionType optionType = OptionType::NONE;

  // numeric range
  int value = 0;
  int minValue = 0;
  int maxValue = 100;
  int increment = 1;

  // string options
  const char **options = nullptr;
  int optionCount = 0;
  int selectedOption = 0;
};

void printMenu(const MenuEntry a[], int size);

const float menuIndent = 5;
const float menuSpacing = 1;
const uint8_t menuOffsetY = 1;
const float highlightedIndent = 2;
const uint8_t selectionOffsetY = 1;
const int visibleEntries = 3;
