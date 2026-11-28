#pragma once
#include <Arduino.h>

void renderPlayingNow(String trackName, unsigned long elapsedPlaybackMiliseconds, unsigned long totalTrackMiliseconds);
void handlePlayingNow();
