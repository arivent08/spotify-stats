// streams.c
// Spotify Stats
// Author: Felix
//
// Handles importing, parsing and storing Spotify streaming
// history, including dynamic memory management.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include "cJSON.h"

#include "streams.h"

// Static helper function prototypes

static char *create_album_key(
    const char *artist,
    const char *album
);

// Public functions

char *read_file(const char *filename) {
    FILE *file = fopen(filename, "rb");

    if (file == NULL) {
        printf("Error: could not open file.\n");
        return NULL;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        printf("Error: file seek SEEK_END unsuccessful.\n");
        return NULL;
    }
    long size = ftell(file);
    if (size < 0) {
        fclose(file);
        return NULL;
    }
    if (fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);
        printf("Error: file seek SEEK_SET unsuccessful.\n");
        return NULL;
    }

    char *buffer = malloc(size + 1);
    if (buffer == NULL) {
        fclose(file);
        return NULL;
    }
    size_t bytes = fread(buffer, 1, size, file);
    if (bytes != (size_t)size) {
        free(buffer);
        fclose(file);
        printf("Error: file read unsuccessful.\n");
        return NULL;
    }
    buffer[bytes] = '\0';

    fclose(file);

    return buffer;
}

struct history *create_history(void) {
    struct history *history = malloc(sizeof(struct history));
    if (history == NULL) {
        return NULL;
    }
    history->streams = malloc(INITIAL_CAPACITY * sizeof(struct stream));
    if (history->streams == NULL) {
        free(history);
        return NULL;
    }
    history->count = 0;
    history->capacity = INITIAL_CAPACITY;

    return history;
}

int append_stream(struct history *history, struct stream stream) {
    if (history->count == history->capacity) {
        struct stream *temp = realloc(history->streams, 
            history->capacity * 2  * sizeof(struct stream));
        
        if (temp == NULL) {
            return 0;
        }

        history->streams = temp;
        history->capacity *= 2;
    }

    history->streams[history->count] = stream;
    history->count++;

    return 1;
}

void free_history(struct history *history) {
    if (history == NULL) {
        return;
    }

    for (size_t i = 0; i < history->count; i++) {
        free_stream(&history->streams[i]);
    }

    free(history->streams);
    free(history);
}

char *copy_string(const char *source) {
    if (source == NULL) {
        return NULL;
    }

    char *copy = malloc(strlen(source) + 1);
    if (copy == NULL) {
        return NULL;
    }

    strcpy(copy, source);

    return copy;
}

int import_file(struct history *history, const char *filename) {
    char *json = read_file(filename);

    if (json == NULL) {
        return 0;
    }

    cJSON *root = cJSON_Parse(json);
    free(json);

    if (root == NULL) {
        return 0;
    }

    if (!cJSON_IsArray(root)) {
        cJSON_Delete(root);
        return 0;
    }

    // stream conversion loop
    cJSON *entry = NULL;

    cJSON_ArrayForEach(entry, root) {
        struct stream stream = {0};
        if (!parse_stream(entry, &stream)) {
            continue;
        }

        if (!append_stream(history, stream)) {
            free_stream(&stream);
            cJSON_Delete(root);
            return 0;
        }
    }

    cJSON_Delete(root);
    return 1;
}

int parse_stream(cJSON *entry, struct stream *stream) {
    cJSON *track = cJSON_GetObjectItemCaseSensitive(
        entry, "master_metadata_track_name"
    );
    cJSON *artist = cJSON_GetObjectItemCaseSensitive(
        entry, "master_metadata_album_artist_name"
    );
    cJSON *album = cJSON_GetObjectItemCaseSensitive(
        entry, "master_metadata_album_album_name"
    );
    cJSON *timestamp = cJSON_GetObjectItemCaseSensitive(
        entry, "ts"
    );
    cJSON *uri = cJSON_GetObjectItemCaseSensitive(
        entry, "spotify_track_uri"
    );
    cJSON *ms_played = cJSON_GetObjectItemCaseSensitive(
        entry, "ms_played"
    );

    if (!cJSON_IsString(track) || !cJSON_IsString(artist) || 
        !cJSON_IsString(album) || !cJSON_IsString(timestamp) || 
        !cJSON_IsString(uri) || !cJSON_IsNumber(ms_played)
    ) {
        return 0;
    }

    stream->track = copy_string(track->valuestring);
    stream->artist = copy_string(artist->valuestring);
    stream->album = copy_string(album->valuestring);
    stream->album_key = create_album_key(artist->valuestring, album->valuestring);
    stream->timestamp = copy_string(timestamp->valuestring);
    stream->uri = copy_string(uri->valuestring);
    stream->ms_played = ms_played->valueint;

    if (
        stream->track == NULL || stream->artist == NULL || 
        stream->album == NULL || stream->album_key == NULL ||
        stream->timestamp == NULL || stream->uri == NULL
    ) {
        free_stream(stream);
        return 0;
    }

    return 1;
}

void free_stream(struct stream *stream) {
    if (stream == NULL) {
        return;
    }

    free(stream->track);
    free(stream->artist);
    free(stream->album);
    free(stream->album_key);
    free(stream->timestamp);
    free(stream->uri);
}

int import_directory(struct history *history, const char *dirname) {
    DIR *dir = opendir(dirname);
    
    if (dir == NULL) {
        return 0;
    }

    struct dirent *entry = readdir(dir);
    while (entry != NULL) {
        char *extension = strrchr(entry->d_name, '.');

        if (extension != NULL && strcmp(extension, ".json") == 0) {
            size_t length = strlen(dirname) + strlen(entry->d_name) + 2;
            char *path = malloc(length);
            if (path == NULL) {
                closedir(dir);
                return 0;
            }
            strcpy(path, dirname);
            strcat(path, "/");
            strcat(path, entry->d_name);

            if (!import_file(history, path)) {
                free(path);
                closedir(dir);
                return 0;
            }

            free(path);
        }
        entry = readdir(dir);
    }

    closedir(dir);
    return 1;
}

// Static helper functions

static char *create_album_key(
    const char *artist,
    const char *album
) {
    int length = snprintf(NULL, 0, "%zu:%s:%s", strlen(artist), artist, album);
    if (length < 0) {
        return NULL;
    }

    char *key = malloc((size_t) length + 1);
    if (key == NULL) {
        return NULL;
    }

    snprintf(key, (size_t) length + 1, "%zu:%s:%s", strlen(artist), artist, album);

    return key;
}