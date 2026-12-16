// stats.h
// Spotify Stats
// Author: Felix
//
// Defines statistical and ranking data structures and declares
// functions for analysing Spotify streaming history.

#ifndef STATS_H
#define STATS_H

#include "streams.h"

struct stream_stats {
    size_t streams;
    long long total_time; // in milliseconds
    const struct stream *representative;
};

struct ranking_entry {
    const char *key;
    struct stream_stats stats;
};

// Returns the total listening time in milliseconds.
long long total_listening_time(const struct history *history);

// Returns the average stream duration in milliseconds.
double average_stream_duration(const struct history *history);

// Returns a pointer to the stream with the longest runtime.
const struct stream *longest_stream(const struct history *history);

// Counts unique tracks, storing the result in *count.
// Returns 1 on success or 0 on allocation failure.
int unique_track_count(const struct history *history, size_t *count);

// Counts unique artists, storing the result in *count.
// Returns 1 on success or 0 on allocation failure.
int unique_artist_count(const struct history *history, size_t *count);

// Counts unique albums, storing the result in *count.
// Returns 1 on success or 0 on allocation failure.
int unique_album_count(const struct history *history, size_t *count);

struct ranking_entry *rank_tracks_by_streams(
    const struct history *history,
    size_t *count
);

struct ranking_entry *rank_tracks_by_time(
    const struct history *history,
    size_t *count
);

struct ranking_entry *rank_artists_by_streams(
    const struct history *history,
    size_t *count
);

struct ranking_entry *rank_artists_by_time(
    const struct history *history,
    size_t *count
);

struct ranking_entry *rank_albums_by_streams(
    const struct history *history,
    size_t *count
);

struct ranking_entry *rank_albums_by_time(
    const struct history *history,
    size_t *count
);

#endif