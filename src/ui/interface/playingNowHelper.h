#pragma once
#include <stddef.h>

void formatMillisecondsToMinutes(unsigned long elapsedPlaybackMilliseconds,
                                 char *buffer, size_t bufferSize);
