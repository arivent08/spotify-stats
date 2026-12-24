// filter.c
// Spotify Stats
// Author: Felix
//

#include <string.h>
#include <strings.h>

#include "filter.h"

bool stream_matches_filter(const struct stream *stream, const struct filter *filter) {
    if (stream->ms_played < filter->min_duration) {
        return false;
    }

    if (filter->start_date != NULL && strncmp(stream->timestamp, filter->start_date, DATE_LENGTH) < 0) {
        return false;
    }

    if (filter->end_date != NULL && strncmp(stream->timestamp, filter->end_date, DATE_LENGTH) > 0) {
        return false;
    }

    if (filter->year != NULL && strncmp(stream->timestamp, filter->year, YEAR_LENGTH) != 0) {
        return false;
    }

    if (filter->artist != NULL && strcasecmp(stream->artist, filter->artist)) {
        return false;
    }

    if (filter->album != NULL && strcasecmp(stream->album, filter->album)) {
        return false;
    }

    if (filter->track_name != NULL && strcasecmp(stream->track, filter->track_name)) {
        return false;
    }

    if (filter->track_uri != NULL && strcmp(stream->uri, filter->track_uri)) {
        return false;
    }

    return true;
}

struct history *filter_history(const struct history *history, const struct filter *filter) {
    struct history *filtered = create_history();
    if (filtered == NULL) {
        return NULL;
    }
    filtered->owns_strings = false;

    for (size_t i = 0; i < history->count; i++) {
        if (stream_matches_filter(&history->streams[i], filter)) {
            if (!append_stream(filtered, history->streams[i])) {
                free_history(filtered);
                return NULL;
            }            
        }
    }

    return filtered;
}
