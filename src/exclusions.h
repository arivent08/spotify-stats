// exclusions.h
// Spotify Stats
// Author: Felix
//

#ifndef EXCLUSIONS_H
#define EXCLUSIONS_H

#include <stdbool.h>
#include "streams.h"

#define EXCLUSIONS_PATH "data/exclusions.json"

struct exclusions {
    struct hash_table *tracks;
    struct hash_table *artists;
};

struct exclusions *create_exclusions(void);

void free_exclusions(struct exclusions *exclusions);

bool exclude_track(struct exclusions *exclusions, const char *uri);

bool exclude_artist(struct exclusions *exclusions, const char *artist);

bool restore_track(struct exclusions *exclusions, const char *uri);

bool restore_artist(struct exclusions *exclusions, const char *artist);

bool stream_is_excluded(
    const struct stream *stream,
    const struct exclusions *exclusions
);

struct history *apply_exclusions(
    const struct history *history,
    const struct exclusions *exclusions
);

struct exclusions *load_exclusions(const char *path);

bool save_exclusions(
    const struct exclusions *exclusions,
    const char *path
);

#endif