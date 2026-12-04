#include "playingNow.h"

#include "interface/playingNowHelper.h"
#include "interface/screenController.h"
#include "oled/oled.h"
#include "rotary/rotary.h"

#include <Adafruit_SSD1306.h>

void renderPlayingNow(String trackTitle,
                      unsigned long elapsedPlaybackMilliseconds,
                      unsigned long totalTrackMilliseconds) {
  display.setFont(u8g2_font_b12_t_japanese1);
  display.setTextColor(SSD1306_WHITE);
  display.renderScrollingText(trackTitle, display.titleScroll, 0, 5,
                              oled0ScreenWidth - getPercentagePixelWidth(25));
  display.setFont(u8g2_font_5x7_mr);
  display.println(millisecondsToMinutes(elapsedPlaybackMilliseconds) + " - " +
                  millisecondsToMinutes(totalTrackMilliseconds));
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
