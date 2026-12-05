#include "screenController.h"

#include "hardware/oled/oled.h"
#include "ui/screens/mainMenu/mainMenu.h"
#include "ui/screens/playingNow/playingNow.h"
#include "ui/screens/settings/settings.h"

#include <Arduino.h>
#include <cmath>
#include <vector>

bool screenRefresh = true;

std::vector<Screens::Screen> screenStack = {Screens::POWER_MENU,
                                            Screens::PLAYING_NOW};

ScreenState currentScreen{screenStack.back(), -1, 0, 0, false};

void initializeScreen(Screens::Screen screen) {
  switch (screen) {
  case Screens::MAIN_MENU:
    initializeMainMenu();
    break;

  case Screens::SETTINGS:
    initializeSettingsMenu();
    break;

  case Screens::PLAYING_NOW:
    // initializePlayingNow();
    break;

  default:
    break;
  }
}

void pushScreen(Screens::Screen screen) {
  screenStack.push_back(screen);
  currentScreen.screen = screen;

  initializeScreen(screen);
  screenRefresh = true;
}

void previousScreen() {
  if (screenStack.size() <= 1)
    return;

  screenStack.pop_back();
  currentScreen.screen = screenStack.back();

  initializeScreen(currentScreen.screen);
  screenRefresh = true;
}

void screenHandler() {
  switch (currentScreen.screen) {

  case Screens::PLAYING_NOW:
    handlePlayingNow();
    break;
  case Screens::MAIN_MENU:
    handleMainMenu();
    break;
  case Screens::SETTINGS:
    handleSettingsMenu();
    break;
  }
}

void renderScreen() {
  if (!screenRefresh)
    return;
  screenRefresh = false;
  // make screenRefresh true every single time it's needed!

  display.clearDisplay();

  switch (currentScreen.screen) {
    case Screens::NONE:
    break;

    case Screens::POWER_MENU:
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("power menu");
    break;

  case Screens::PLAYING_NOW:
    renderPlayingNow("abcdef 漢字, かんじ, カンジ", 300000, 500000);
    break;

  case Screens::MAIN_MENU:
    renderMainMenu();
    break;

  case Screens::SETTINGS:
    renderSettingsMenu();
    break;
    /*
      case QUEUE:
        renderQueue();
        break;

      case SETTINGS:
        renderSettings();
        break;
    */
  }
  display.display();
}

int getPercentagePixelWidth(float percentage, int areaWidth) {
  return round((areaWidth * percentage / 100));
}

int getPercentagePixelHeight(float percentage, int areaHeight) {
  return round((areaHeight * percentage / 100));
}

uint16_t getTextHeight() {
  int16_t x1, y1;
  uint16_t w, h;

  display.getTextBounds("getTextHeight", 0, 0, &x1, &y1, &w, &h);

  return h;
}
