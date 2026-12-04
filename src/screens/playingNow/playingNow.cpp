#include "Adafruit_SSD1306.h"
#include "interface/screenController.h"
#include "oled/oled.h"
#include "rotary/rotary.h"

void renderPlayingNow(String trackName,
                      unsigned long elapsedPlaybackMiliseconds,
                      unsigned long totalTrackMiliseconds) {
  display.setFont(u8g2_font_unifont_t_japanese1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(trackName);
  display.setFont(u8g2_font_5x7_mr);
  display.println(elapsedPlaybackMiliseconds);
  display.println(totalTrackMiliseconds);
}

void handlePlayingNow() {
  if (buttonShortPress) {
    buttonShortPress = false;
    pushScreen(Screens::MAIN_MENU);
  }

  if (buttonDoublePress) {
    buttonDoublePress = false;
    pushScreen(Screens::POWER_MENU);
  }

  if (buttonLongPress) {
    buttonLongPress = false;
    // pause
  }
  screenRefresh = true;

  if (buttonTriplePress) {
    buttonTriplePress = false;
    // skip track
  }
}
