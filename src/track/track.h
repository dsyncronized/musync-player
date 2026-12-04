#pragma once

#include <string>
#include <cstdint>

struct Track {
    int id;
    std::string title;
    std::string album;
    std::string artist;
    uint32_t totalMilliseconds;
    uint32_t elapsedMilliseconds;
    std::string path;
};
