// main.c
// Spotify Stats
// Author: Felix
//
// Entry point for the Spotify Stats application. Handles data
// import, program execution and presentation of statistics.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hash_table.h"
#include "streams.h"
#include "stats.h"

int main(void) {
    struct history *history = create_history();

    if (history == NULL) {
        return 1;
    }
    
    if (!import_directory(history, "data/raw")) {
        free_history(history);
        return 1;
    }

    printf("Imported %zu streams.\n", history->count);

    long long total = total_listening_time(history);
    printf("Total listening time: %.2f hours\n", total / 3600000.0);

    printf("Average stream duration: %.2f seconds\n",
        average_stream_duration(history) / 1000.0);
    
    const struct stream *longest = longest_stream(history);

    if (longest != NULL) {
        printf("Longest stream: %s by %s (%.2f minutes)\n",
            longest->track,
            longest->artist,
            longest->ms_played / 60000.0);
    }

    size_t count;
    if (unique_track_count(history, &count)) {
        printf("Unique track count: %zu\n", count);
    }
    if (unique_artist_count(history, &count)) {
        printf("Unique artist count: %zu\n", count);
    }
    if (unique_album_count(history, &count)) {
        printf("Unique album count: %zu\n", count);
    }

    free_history(history);
    return 0;
}