// filter.h
// Spotify Stats
// Author: Felix
//

#ifndef FILTER_H
#define FILTER_H

#include <stdbool.h>
#include "streams.h"

struct filter {
    long long min_duration; // in milliseconds
    const char *start_date;
    const char *end_date;
    const char *artist;
    const char *album;
    const char *track_name;
    const char *track_uri;
};

// checks if a given stream is within the restrictions specified by the filter
bool stream_matches_filter(const struct stream *stream, const struct filter *filter);

// creates a filtered history based on the specified restrictions
struct history *filter_history(const struct history *history, const struct filter *filter);

#endif