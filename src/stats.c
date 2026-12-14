// stats.c

#include "stats.h"

long long total_listening_time(const struct history *history) {
    long long total = 0;

    for (size_t i = 0; i < history->count; i++) {
        total += history->streams[i].ms_played;
    }

    return total;
}

double average_stream_duration(const struct history *history) {
    if (history->count == 0) {
        return 0.0;
    }

    double average = total_listening_time(history) / (history->count * 1.0);

    return average;
}

const struct stream *longest_stream(const struct history *history) {
    if (history->count == 0) {
        return NULL;
    }

    const struct stream *longest = history->streams;

    for (size_t i = 1; i < history->count; i++) {
        if (longest->ms_played < history->streams[i].ms_played) {
            longest = &history->streams[i];
        }
    }

    return longest;
}
