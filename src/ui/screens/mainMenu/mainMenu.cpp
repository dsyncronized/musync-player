#include "mainMenu.h"

#include "HardwareSerial.h"
#include "hardware/oled/oled.h"
#include "hardware/rotary/rotary.h"
#include "ui/interface/menuRenderer.h"
#include "ui/interface/screenController.h"

#include <algorithm>
#include <iterator>

MenuEntry mainMenu[] = {
    {.label = "Back"},
    {.label = "Queue", .destination = Screens::QUEUE},
    {.label = "Playlists", .destination = Screens::PLAYLISTS},
    {.label = "Folders", .destination = Screens::FOLDERS},
    {.label = "Settings", .destination = Screens::SETTINGS},
};
const int mainMenuSize = std::size(mainMenu);

void renderMainMenu() {
  printHeader(headerLabel);
  printMenu(mainMenu, mainMenuSize);
}
void initializeMainMenu() {
  currentScreen.selectedIndex = 0;
  currentScreen.firstVisibleIndex = 0;
  renderMainMenu();
}

void handleMainMenu() {
  if (buttonShortPress) {
    buttonShortPress = false;
    if (currentScreen.selectedIndex == 0) {
      previousScreen();
    } else {
      pushScreen(mainMenu[currentScreen.selectedIndex].destination);
    }
  }

  if (buttonDoublePress) {
    buttonDoublePress = false;
    previousScreen();
  }

  if (rotaryDelta != 0) {
    Serial.println(rotaryDelta);
    currentScreen.selectedIndex = std::clamp(
        currentScreen.selectedIndex + rotaryDelta, 0, mainMenuSize - 1);
    Serial.println(currentScreen.selectedIndex);
    rotaryDelta = 0;
    if (currentScreen.selectedIndex < currentScreen.firstVisibleIndex) {
      currentScreen.firstVisibleIndex = currentScreen.selectedIndex;
    }

    if (currentScreen.selectedIndex >=
        currentScreen.firstVisibleIndex + visibleEntries) {
      currentScreen.firstVisibleIndex =
          currentScreen.selectedIndex - visibleEntries + 1;
    }
    screenRefresh = true;
  }
}
