#include "playingNowHelper.h"

#include <cstdio>

void formatMillisecondsToMinutes(unsigned long milliseconds, char *buffer,
                                 size_t bufferSize) {
  unsigned long elapsedMinutes = milliseconds / 60000;
  unsigned long elapsedSeconds = (milliseconds / 1000) % 60;
  snprintf(buffer, bufferSize, "%lu:%02lu", elapsedMinutes, elapsedSeconds);
}
