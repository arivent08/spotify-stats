// stats.h

#ifndef STATS_H
#define STATS_H

#include "streams.h"

// Returns the total listening time in milliseconds.
long long total_listening_time(const struct history *history);

// Returns the average stream duration in milliseconds.
double average_stream_duration(const struct history *history);

// Returns a pointer to the stream with the longest runtime.
const struct stream *longest_stream(const struct history *history);

#endif