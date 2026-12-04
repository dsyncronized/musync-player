#pragma once
#include <Arduino.h>

void renderPlayingNow(String trackName, unsigned long elapsedPlaybackMilliseconds, unsigned long totalTrackMilliseconds);
void handlePlayingNow();
