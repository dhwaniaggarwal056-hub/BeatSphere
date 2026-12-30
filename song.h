#ifndef SONG_H
#define SONG_H
#include <string>
using namespace std;

struct Song {
    int id = 0;

    string title, artist, genre, album, trackId, spotifyGenre;

    float rating = 0, danceability = 0, energy = 0, loudness = 0;
    float speechiness = 0, acousticness = 0, instrumentalness = 0;
    float liveness = 0, valence = 0, tempo = 0;

    int popularity = 0, duration = 0, key = 0, mode = 0, timeSignature = 0;

    long long durationMs = 0;

    bool explicitTrack = false;
};

#endif