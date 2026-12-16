// stats.c
// Spotify Stats
// Author: Felix
//
// Implements listening statistics and rankings for Spotify
// streaming history, including tracks, artists and albums.

#include <stdio.h>
#include <stdlib.h>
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
static const char *get_album_key(const struct stream *stream);
static struct hash_table *aggregate_streams(
    const struct history *history,
    const char *(*get_key)(const struct stream *)
);
static struct ranking_entry *extract_rankings(
    const struct hash_table *table
);
static int compare_stream_counts(
    const void *a,
    const void *b
);
static int compare_listening_time(
    const void *a,
    const void *b
);
static struct ranking_entry *generate_rankings(
    const struct history *history,
    const char *(*get_key)(const struct stream *),
    int (*compare)(const void *, const void *),
    size_t *count
);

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
    return unique_data_count(history, count, get_album_key);
}

struct ranking_entry *rank_tracks_by_streams(
    const struct history *history,
    size_t *count
) {
    return generate_rankings(history, get_track_uri, compare_stream_counts, count);
}

struct ranking_entry *rank_tracks_by_time(
    const struct history *history,
    size_t *count
) {
    return generate_rankings(history, get_track_uri, compare_listening_time, count);
}

struct ranking_entry *rank_artists_by_streams(
    const struct history *history,
    size_t *count
) {
    return generate_rankings(history, get_artist_name, compare_stream_counts, count);
}

struct ranking_entry *rank_artists_by_time(
    const struct history *history,
    size_t *count
) {
    return generate_rankings(history, get_artist_name, compare_listening_time, count);
}

struct ranking_entry *rank_albums_by_streams(
    const struct history *history,
    size_t *count
) {
    return generate_rankings(history, get_album_key, compare_stream_counts, count);
}

struct ranking_entry *rank_albums_by_time(
    const struct history *history,
    size_t *count
) {
    return generate_rankings(history, get_album_key, compare_listening_time, count);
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
        bool inserted;
        if (hash_table_insert(
            table, get_key(&history->streams[i]), &inserted
        ) == NULL) {
            free_hash_table(table, NULL);
            return 0;
        }
    }

    *count = table->count;

    free_hash_table(table, NULL);
    return 1;
}

static const char *get_track_uri(const struct stream *stream) {
    return stream->uri;
}

static const char *get_artist_name(const struct stream *stream) {
    return stream->artist;
}

static const char *get_album_key(const struct stream *stream) {
    return stream->album_key;
}

static struct hash_table *aggregate_streams(
    const struct history *history,
    const char *(*get_key)(const struct stream *)
) {
    struct hash_table *table = create_hash_table();
    if (table == NULL) {
        return NULL;
    }

    for (size_t i = 0; i < history->count; i++) {
        const struct stream *stream = &history->streams[i];

        // Process this individual stream
        bool inserted;
        struct hash_node *node = hash_table_insert(
            table, get_key(stream), &inserted
        );
        if (node == NULL) {
            // error
            free_hash_table(table, free);
            return NULL;
        }
        if (inserted) {
            // new
            struct stream_stats *stats = malloc(sizeof(struct stream_stats));
            if (stats == NULL) {
                free_hash_table(table, free);
                return NULL;
            }
            stats->representative = stream;
            stats->streams = 1;
            stats->total_time = stream->ms_played;
            node->value = stats;
        } else {
            struct stream_stats *stats = node->value;
            stats->streams++;
            stats->total_time += stream->ms_played;
        }
    }

    return table;
}

static struct ranking_entry *extract_rankings(
    const struct hash_table *table
) {
    if (table->count == 0) {
        return NULL;
    }
    struct ranking_entry *rankings = 
        malloc(sizeof(struct ranking_entry) * table->count);
    if (rankings == NULL) {
        return NULL;
    }

    size_t array_index = 0;
    for (size_t i = 0; i < table->capacity; i++) {
        struct hash_node *curr = table->buckets[i];
        while (curr != NULL) {
            rankings[array_index].key = curr->key;
            struct stream_stats *stats = curr->value;
            rankings[array_index].stats = *stats;

            array_index++;
            curr = curr->next;
        }
    }

    return rankings;
}

static int compare_stream_counts(
    const void *a,
    const void *b
) {
    const struct ranking_entry *entry_a = a;
    const struct ranking_entry *entry_b = b;
    
    if (entry_a->stats.streams > entry_b->stats.streams) {
        return -1;
    }
    if (entry_a->stats.streams < entry_b->stats.streams) {
        return 1;
    }

    return 0;
}

static int compare_listening_time(
    const void *a,
    const void *b
) {
    const struct ranking_entry *entry_a = a;
    const struct ranking_entry *entry_b = b;
    
    if (entry_a->stats.total_time > entry_b->stats.total_time) {
        return -1;
    }
    if (entry_a->stats.total_time < entry_b->stats.total_time) {
        return 1;
    }

    return 0;
}

static struct ranking_entry *generate_rankings(
    const struct history *history,
    const char *(*get_key)(const struct stream *),
    int (*compare)(const void *, const void *),
    size_t *count
) {
    *count = 0;

    struct hash_table *table = aggregate_streams(history, get_key);
    if (table == NULL) {
        return NULL;
    }

    *count = table->count;
    struct ranking_entry *rankings = extract_rankings(table);
    free_hash_table(table, free);

    if (rankings == NULL) {
        *count = 0;
        return NULL;
    }

    qsort(rankings, *count, sizeof(struct ranking_entry), compare);

    return rankings;
}
