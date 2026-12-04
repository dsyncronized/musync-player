#pragma once
#include <vector>
#include "library/track/track.h"

void initDatabase();
void createTables();
void closeDatabase();
bool insertTrack(const Track& track);
std::vector<Track> getTracksByAlbum(
    int albumId,
    int offset,
    int limit
);
std::vector<Track> getTracksByArtist(
    int artistId,
    int offset,
    int limit
);
