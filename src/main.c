// main.c
// Spotify Stats
// Author: Felix
//
// Entry point for the Spotify Stats application. Handles data
// import, program execution and presentation of statistics.

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "exclusions.h"
#include "filter.h"
#include "hash_table.h"
#include "streams.h"
#include "stats.h"

int main(void) {
    const char *path = "data/exclusions.json";

    struct exclusions *exclusions = load_exclusions(path);
    if (exclusions == NULL) {
        return 1;
    }

    if (!restore_artist(exclusions, "BLACKPINK") ||
        !exclude_artist(exclusions, "tripleS") ||
        !exclude_track(exclusions, "spotify:track:test10")) {
        free_exclusions(exclusions);
        return 1;
    }

    bool success = save_exclusions(exclusions, path);
    free_exclusions(exclusions);

    return success ? 0 : 1;
}