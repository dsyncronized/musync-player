#include "playingNowHelper.h"

#include <cstdio>

void formatMillisecondsToMinutes(unsigned long elapsedPlaybackMilliseconds,
                                 char *buffer, size_t bufferSize) {
  unsigned long elapsedMinutes = elapsedPlaybackMilliseconds / 60000;
  unsigned long elapsedSeconds = (elapsedPlaybackMilliseconds / 1000) % 60;
  snprintf(buffer, bufferSize, "%lu:%02lu", elapsedMinutes, elapsedSeconds);
}
