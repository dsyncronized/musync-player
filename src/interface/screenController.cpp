#include "interface/screenController.h"
#include "interface/menu/menu.h"
#include "interface/playingNow/playingNow.h"
#include "oled/oled.h"
#include "rotary/rotary.h"
#include <Arduino.h>
#include <vector>

bool screenRefresh = true;

const char *mainMenu[3] = {
    "Settings",
    "wowie",
    "wowie",
};

std::vector<Screen> screenStack = {POWER_MENU, PLAYING_NOW};
Screen currentScreen = screenStack.back();

void pushScreen(Screen screen) {
  screenStack.push_back(screen);
  currentScreen = screenStack.back();
}

void previousScreen() {
  if (screenStack.size() <= 1)
    return;

  screenStack.pop_back();
  currentScreen = screenStack.back();
}

void screenHandler() {
  switch (currentScreen) {

  case PLAYING_NOW:
    handlePlayingNow();
    break;
  case MAIN_MENU:
    handleMainMenu();
    break;

  case POWER_MENU:
    handlePowerMenu();
    break;
  }
}

void renderScreen() {
  if (!screenRefresh)
    return;
  screenRefresh = false;
  // make screenRefresh true every single time it's needed!

  display.clearDisplay();

  switch (currentScreen) {
  case POWER_MENU:
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("power menu");
    display.display();
    break;

  case PLAYING_NOW:
    renderPlayingNow("aria math", 300000, 500000);
    break;

  case MAIN_MENU:
    printArray(mainMenu, 2);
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
