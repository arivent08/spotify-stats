// exclusions.c
// Spotify Stats
// Author: Felix
//

#include <stdlib.h>
#include "cJSON.h"
#include "hash_table.h"
#include "streams.h"
#include "utils.h"

#include "exclusions.h"

// Static helper function prototypes

static bool load_exclusion_array(
    struct hash_table *table,
    const cJSON *array
);

static bool save_exclusion_array(
    const struct hash_table *table,
    cJSON *array
);

// Public functions

struct exclusions *create_exclusions(void) {
    struct exclusions *exclusions = malloc(sizeof(struct exclusions));
    if (exclusions == NULL) {
        return NULL;
    }

    exclusions->tracks = create_hash_table();
    exclusions->artists = create_hash_table();
    if (exclusions->artists == NULL || exclusions->tracks == NULL) {
        free_exclusions(exclusions);
        return NULL;
    }

    exclusions->artists->owns_keys = true;
    exclusions->tracks->owns_keys = true;

    return exclusions;
}

void free_exclusions(struct exclusions *exclusions) {
    if (exclusions == NULL) {
        return;
    }

    free_hash_table(exclusions->artists, NULL);
    free_hash_table(exclusions->tracks, NULL);
    free(exclusions);

    return;
}

bool exclude_track(struct exclusions *exclusions, const char *uri) {
    bool inserted;
    return hash_table_insert(exclusions->tracks, uri, &inserted) != NULL;
}

bool exclude_artist(struct exclusions *exclusions, const char *artist) {
    bool inserted;
    return hash_table_insert(exclusions->artists, artist, &inserted) != NULL;
}

bool restore_track(struct exclusions *exclusions, const char *uri) {
    return hash_table_remove(exclusions->tracks, uri, NULL);
}

bool restore_artist(struct exclusions *exclusions, const char *artist) {
    return hash_table_remove(exclusions->artists, artist, NULL);
}

bool stream_is_excluded(
    const struct stream *stream,
    const struct exclusions *exclusions
) {
    return hash_table_contains(exclusions->tracks, stream->uri) || 
           hash_table_contains(exclusions->artists, stream->artist);
}

struct history *apply_exclusions(
    const struct history *history,
    const struct exclusions *exclusions
) {
    struct history *cleaned = create_history();
    if (cleaned == NULL) {
        return NULL;
    }
    cleaned->owns_strings = false;

    for (size_t i = 0; i < history->count; i++) {
        if (!stream_is_excluded(&history->streams[i], exclusions)) {
            if (!append_stream(cleaned, history->streams[i])) {
                free_history(cleaned);
                return NULL;
            }            
        }
    }

    return cleaned;
}

struct exclusions *load_exclusions(const char *path) {
    struct exclusions *exclusions = create_exclusions();
    if (exclusions == NULL) {
        return NULL;
    }
    
    bool not_found;
    char *file = read_file(path, &not_found);
    if (file == NULL) {
        if (not_found) {
            return exclusions;
        } else {
            free_exclusions(exclusions);
            return NULL;
        }
    }

    // continue to json parsing
    cJSON *root = cJSON_Parse(file);
    free(file);

    if (root == NULL || !cJSON_IsObject(root)) {
        free_exclusions(exclusions);
        cJSON_Delete(root);
        return NULL;
    }

    cJSON *artists = cJSON_GetObjectItemCaseSensitive(root, "artists");
    cJSON *tracks = cJSON_GetObjectItemCaseSensitive(root, "tracks");
    if (!load_exclusion_array(exclusions->artists, artists) || 
        !load_exclusion_array(exclusions->tracks, tracks)) {
        free_exclusions(exclusions);
        cJSON_Delete(root);
        return NULL;
    }

    cJSON_Delete(root);

    return exclusions;
}

bool save_exclusions(
    const struct exclusions *exclusions,
    const char *path
) {
    cJSON *json = cJSON_CreateObject();
    if (json == NULL) {
        return false;
    }

    cJSON *artists = cJSON_AddArrayToObject(json, "artists");
    cJSON *tracks = cJSON_AddArrayToObject(json, "tracks");
    if (!save_exclusion_array(exclusions->artists, artists) || 
        !save_exclusion_array(exclusions->tracks, tracks)) {
        cJSON_Delete(json);
        return false;
    }

    char *output = cJSON_Print(json);
    cJSON_Delete(json);

    if (output == NULL) {
        return false;
    }

    bool success = write_file(path, output);
    cJSON_free(output);

    return success;
}

// Static helper functions

static bool load_exclusion_array(
    struct hash_table *table,
    const cJSON *array
) {
    if (!cJSON_IsArray(array)) {
        return false;
    }

    cJSON *entry = NULL;

    bool inserted;
    cJSON_ArrayForEach(entry, array) {
        if (!cJSON_IsString(entry)) {
            return false;
        }
        if (!hash_table_insert(table, entry->valuestring, &inserted)) {
            return false;
        }
    }

    return true;
}

static bool save_exclusion_array(
    const struct hash_table *table,
    cJSON *array
) {
    if (!cJSON_IsArray(array)) {
        return false;
    }

    for (size_t i = 0; i < table->capacity; i++) {
        struct hash_node *curr = table->buckets[i];
        while (curr != NULL) {
            cJSON *item = cJSON_CreateString(curr->key);
            if (item == NULL) {
                return false;
            }
            if (!cJSON_AddItemToArray(array, item)) {
                cJSON_Delete(item);
                return false;
            }
            curr = curr->next;
        }
    }

    return true;
}
