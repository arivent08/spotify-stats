// stats.fm if it was good
// main.c

#include <stdio.h>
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

    free_history(history);
    return 0;
}