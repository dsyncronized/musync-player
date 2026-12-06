#pragma once

#include "hardware/oled/oled.h"
#include <cstdint>
namespace Screens {
enum Screen {
  NONE,
  POWER_MENU,
  PLAYING_NOW,
  MAIN_MENU,
  QUEUE,
  PLAYLISTS,
  FOLDERS,
  LIBRARY,
  ALL_TRACKS,
  ALBUMS,
  ARTISTS,
  ALBUM_TRACKS,
  ARTIST_DISCOGRAPHY,
  SETTINGS,
  BLUETOOTH,
};
}

struct ScreenState {
  Screens::Screen screen;
  int entityId;
  int selectedIndex;
  int firstVisibleIndex;
  bool editingOption;
};

extern ScreenState currentScreen;

extern bool screenRefresh;

void screenHandler();
void renderScreen();
void pushScreen(Screens::Screen screen);
void previousScreen();
int getPercentagePixelWidth(float percentage, int areaWidth = oled0ScreenWidth);
int getPercentagePixelHeight(float percentage,
                             int areaHeight = oled0ScreenHeight);
void drawProgressScreen(int percentage, const char *message);
uint16_t getTextHeight();
