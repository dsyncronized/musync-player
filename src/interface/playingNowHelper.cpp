#include "playingNowHelper.h"

#include <Arduino.h>

String millisecondsToMinutes(unsigned long elapsedPlaybackMilliseconds) {
  unsigned long elapsedMinutes = elapsedPlaybackMilliseconds / 60000;
  unsigned long elapsedSeconds = (elapsedPlaybackMilliseconds / 1000) % 60;
  return String(elapsedMinutes) + ":" +
         (elapsedSeconds < 10 ? "0" : "") + String(elapsedSeconds);
}
