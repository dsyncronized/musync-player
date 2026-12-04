#pragma once
#include "screenController.h"
#include "ui/display/display.h"
#include <Arduino.h>

enum class OptionType { NONE, NUMERIC, STRING };

struct MenuEntry {
  const char *label;
  Screens::Screen destination = Screens::NONE;

  OptionType optionType = OptionType::NONE;

  // label scrolling
  Display::ScrollData labelScroll;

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

void printMenu(MenuEntry a[], int size);
void printHeader(const String label);

const float menuIndent = 5;
const float menuSpacing = 1;
const uint8_t menuOffsetY = 1;
const float highlightedIndent = 2;
const uint8_t selectionOffsetY = 1;
const int visibleEntries = 3;

// 'leftArrow', 5x7px
// created using https://javl.github.io/image2cpp
const uint8_t epd_bitmap_leftArrow[] = {0x00, 0x20, 0x40, 0xf8, 0x40, 0x20};
