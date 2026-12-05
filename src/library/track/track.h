#pragma once

#include <string>
#include <cstdint>

struct Track {
    int trackId;
    std::string title;
    std::string album;
    std::string artist;
    uint32_t totalMilliseconds;
    std::string path;
};
