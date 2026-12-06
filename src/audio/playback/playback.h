#include <stdint.h>

struct Playback {
  int currentTrackId;
  uint32_t elapsedMilliseconds;
  bool isPlaying;
};

Playback playback;

bool setCurrentTrack(int trackId);
bool setPlaybackPlayingState(bool state);
