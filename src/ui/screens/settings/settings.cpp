#include "settings.h"

#include "hardware/oled/oled.h"
#include "hardware/rotary/rotary.h"
#include "settings/settings.h"
#include "ui/interface/menuRenderer.h"
#include "ui/interface/optionController.h"
#include "ui/interface/screenController.h"

#include <algorithm>
#include <iterator>

MenuEntry settingsMenu[] = {
    {.label = "Back"},
    {
        .label = "Volume",
        .optionType = OptionType::NUMERIC,
        .value = settings.volume,
    },
    {.label = "Bluetooth", .destination = Screens::BLUETOOTH},
    {"Settings", Screens::SETTINGS},
};
const int settingsMenuSize = std::size(settingsMenu);

constexpr int volumeMenuIndex = 1;

void renderSettingsMenu() {
  settingsMenu[volumeMenuIndex].value = settings.volume;
  printMenu(settingsMenu, settingsMenuSize);
}
void initializeSettingsMenu() {
  currentScreen.selectedIndex = 0;
  currentScreen.firstVisibleIndex = 0;
  renderSettingsMenu();
}

void handleSettingsMenu() {
  if (buttonShortPress) {
    buttonShortPress = false;
    if (currentScreen.editingOption) {
      currentScreen.editingOption = false;
    } else {
      if (currentScreen.selectedIndex == 0) {
        previousScreen();
      } else {
        currentScreen.editingOption = true;
      }
    }
    screenRefresh = true;
  }

  if (buttonDoublePress) {
    buttonDoublePress = false;
    if (currentScreen.editingOption) {
      currentScreen.editingOption = false;
    } else {
      previousScreen();
    }
    screenRefresh = true;
  }

  if (rotaryDelta != 0) {
    if (currentScreen.editingOption) {
      MenuEntry &entry = settingsMenu[currentScreen.selectedIndex];

      if (currentScreen.selectedIndex == volumeMenuIndex) {
        settings.setVolume(settings.volume + rotaryDelta * entry.increment);
        entry.value = settings.volume;
      } else {
        if (rotaryDelta > 0) {
          for (int i = 0; i < rotaryDelta; i++)
            incrementOption(entry);
        } else {
          for (int i = 0; i > rotaryDelta; i--)
            decrementOption(entry);
        }
      }

    } else {
      currentScreen.selectedIndex = std::clamp(
          currentScreen.selectedIndex + rotaryDelta, 0, settingsMenuSize - 1);

      if (currentScreen.selectedIndex < currentScreen.firstVisibleIndex) {
        currentScreen.firstVisibleIndex = currentScreen.selectedIndex;
      }

      if (currentScreen.selectedIndex >=
          currentScreen.firstVisibleIndex + visibleEntries) {
        currentScreen.firstVisibleIndex =
            currentScreen.selectedIndex - visibleEntries + 1;
      }
    }

    rotaryDelta = 0;
    screenRefresh = true;
  }
}
