#include "interface/screenController.h"
#include "oled/oled.h"
#include "rotary/rotary.h"

void renderPlayingNow(String trackName,
                      unsigned long elapsedPlaybackMiliseconds,
                      unsigned long totalTrackMiliseconds) {
  display.setCursor(0, 0);
  display.println(trackName);
  display.println(elapsedPlaybackMiliseconds);
  display.println(totalTrackMiliseconds);
}

void handlePlayingNow() {
  if (buttonShortPress) {
    buttonShortPress = false;
    pushScreen(MAIN_MENU);
  }

  if (buttonDoublePress) {
    buttonDoublePress = false;
    pushScreen(POWER_MENU);
  }

  if (buttonLongPress) {
    buttonLongPress = false;
    // pause
  }

  /* if (buttonTriplePress) {
      buttonTriplePress = false;
      // skip track
   * }
  */
}
