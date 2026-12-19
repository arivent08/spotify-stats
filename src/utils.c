// utils.c
// Spotify Stats
// Author: Felix
//

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utils.h"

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

char *read_file(const char *filename, bool *not_found) {
    FILE *file = fopen(filename, "rb");
    if (not_found != NULL) {
        *not_found = false;
    }

    if (file == NULL) {
        if (not_found != NULL && errno == ENOENT) {
            *not_found = true;
        }
        return NULL;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return NULL;
    }
    long size = ftell(file);
    if (size < 0) {
        fclose(file);
        return NULL;
    }
    if (fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);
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
        return NULL;
    }
    buffer[bytes] = '\0';

    fclose(file);

    return buffer;
}

bool write_file(const char *filename, const char *content) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        return false;
    }

    if (fputs(content, file) == EOF) {
        fclose(file);
        return false;
    }

    if (fclose(file) == EOF) {
        return false;
    }

    return true;
}
