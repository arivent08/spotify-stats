// filter.h
// Spotify Stats
// Author: Felix
//

#ifndef FILTER_H
#define FILTER_H

#include <stdbool.h>
#include "streams.h"

#define DATE_LENGTH 10
#define YEAR_LENGTH 4

struct filter {
    long long min_duration; // in milliseconds
    const char *start_date;
    const char *end_date;
    const char *year;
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