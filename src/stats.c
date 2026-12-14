// stats.c

#include "hash_table.h"

#include "stats.h"

// Static helper function prototypes

static int unique_data_count(
    const struct history *history, 
    size_t *count, 
    const char *(*get_key)(const struct stream *)
);
static const char *get_track_uri(const struct stream *stream);
static const char *get_artist_name(const struct stream *stream);
static const char *get_album_name(const struct stream *stream);

// Public functions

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

int unique_track_count(const struct history *history, size_t *count) {
    return unique_data_count(history, count, get_track_uri);
}

int unique_artist_count(const struct history *history, size_t *count) {
    return unique_data_count(history, count, get_artist_name);
}

int unique_album_count(const struct history *history, size_t *count) {
    return unique_data_count(history, count, get_album_name);
}

// Static helper functions

static int unique_data_count(
    const struct history *history, 
    size_t *count, 
    const char *(*get_key)(const struct stream *)
) {
    struct hash_table *table = create_hash_table();

    if (table == NULL) {
        return 0;
    }

    for (size_t i = 0; i < history->count; i++) {
        if (!hash_table_insert(table, get_key(&history->streams[i]))) {
            free_hash_table(table);
            return 0;
        }
    }

    *count = table->count;

    free_hash_table(table);
    return 1;
}

static const char *get_track_uri(const struct stream *stream) {
    return stream->uri;
}

static const char *get_artist_name(const struct stream *stream) {
    return stream->artist;
}

static const char *get_album_name(const struct stream *stream) {
    return stream->album;
}