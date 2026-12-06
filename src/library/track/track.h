#pragma once

#include <string>
#include <cstdint>

struct Track {
  int trackId;
  std::string title;
  std::string artist;
  std::string album;
  uint32_t durationMilliseconds;
  std::string path;
};
