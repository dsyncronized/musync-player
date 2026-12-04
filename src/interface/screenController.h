#pragma once

enum Screen {
  POWER_MENU,
  PLAYING_NOW,
  MAIN_MENU,
  //  QUEUE,
  //  PLAYLISTS,
  //  PLAYLIST_SETTINGS,
  //  SETTINGS,
  //  DISPLAY_SETTINGS,
  //  AUDIO_SETTINGS
};

void screenHandler();
void renderScreen();
void pushScreen(Screen screen);
void previousScreen();
int getPercentagePixelWidth(float percentage);
int getPercentagePixelHeight(float percentage);
uint16_t getTextHeight();
