#include "playingNow.h"

#include "config/config.h"
#include "hardware/oled/oled.h"
#include "hardware/rotary/rotary.h"
#include "settings/settings.h"
#include "ui/interface/playingNowHelper.h"
#include "ui/interface/screenController.h"

#include <Adafruit_SSD1306.h>
#include <cstdio>

unsigned long volumeDisplayPeriodMillis = 500;

int volRectX = getPercentagePixelWidth(5);
int volRectY = getPercentagePixelHeight(25);
int volRectW = getPercentagePixelWidth(90);
int volRectH = getPercentagePixelHeight(50);

int bitmapW = 12;
int bitmapH = 12;
int paddingX = 5;

bool volumeIndicatorActive = false;
unsigned long volumeIndicatorActivatedTime = 0;

void renderVolumeIndicator(int volume) {
  // indicator background
  display.fillRect(volRectX, volRectY, volRectW, volRectH, SSD1306_WHITE);

  // headphone glyph
  display.drawBitmap(volRectX + paddingX, volRectY + (volRectH - bitmapH) / 2,
                     epd_bitmap_headphoneGlyph, bitmapW, bitmapH,
                     SSD1306_BLACK);

  // horizontal volume bar
  int lineStartX = volRectX + paddingX + bitmapW + paddingX;
  int lineEndX = volRectX + volRectW - paddingX;
  int availableWidth = lineEndX - lineStartX;
  int barWidth = availableWidth * (constrain(volume, 0, 100) / 100.0f);
  int barHeight = 4;
  int barY = volRectY + (volRectH - barHeight) / 2;

  display.drawRect(lineStartX, barY, availableWidth, barHeight, SSD1306_BLACK);

  if (barWidth > 0) {
    display.fillRect(lineStartX + 1, barY + 1,
                     min(barWidth, availableWidth - 2), barHeight - 2,
                     SSD1306_BLACK);
  }
}

void renderPlayingNow(const char *trackTitle,
                      unsigned long elapsedPlaybackMilliseconds,
                      unsigned long trackDurationMilliseconds) {

  if (volumeIndicatorActive &&
      millis() - volumeIndicatorActivatedTime < volumeDisplayPeriodMillis) {

    renderVolumeIndicator(settings.volume);
    return;
  }

  volumeIndicatorActive = false;

  display.setFont(u8g2_font_b12_t_japanese1);
  display.setTextColor(SSD1306_WHITE);

  display.renderScrollingText(trackTitle, display.titleScroll,
                              getPercentagePixelWidth(10), 5,
                              oled0ScreenWidth - getPercentagePixelWidth(11));

  display.setFont(u8g2_font_5x7_mr);

  constexpr size_t formattedTimeBufferSize = 16;
  constexpr size_t playbackTimeLineBufferSize = 36;
  char elapsedTimeBuffer[formattedTimeBufferSize];
  char totalTimeBuffer[formattedTimeBufferSize];
  char playbackTimeLine[playbackTimeLineBufferSize];

  formatMillisecondsToMinutes(elapsedPlaybackMilliseconds, elapsedTimeBuffer,
                              sizeof(elapsedTimeBuffer));
  formatMillisecondsToMinutes(trackDurationMilliseconds, totalTimeBuffer,
                              sizeof(totalTimeBuffer));
  snprintf(playbackTimeLine, sizeof(playbackTimeLine), "%s - %s",
           elapsedTimeBuffer, totalTimeBuffer);
  display.println(playbackTimeLine);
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

  if (rotaryDelta != 0) {
    settings.setVolume(settings.volume + (rotaryDelta * 5));
    rotaryDelta = 0;

    volumeIndicatorActive = true;
    volumeIndicatorActivatedTime = millis();
    screenRefresh = true;
  }
}
