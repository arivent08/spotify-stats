// streams.h
// Spotify Stats
// Author: Felix
//
// Defines stream and history data structures and declares
// functions for importing and managing streaming history.

#ifndef STREAMS_H
#define STREAMS_H

#include <stddef.h>
#include "cJSON.h"

#define INITIAL_CAPACITY 100

struct stream {
    char *track;
    char *artist;
    char *album;
    char *album_key;
    char *timestamp;
    char *uri;
    int ms_played;
};

struct history {
    struct stream *streams;
    size_t count;
    size_t capacity;
};

// reads a json file and returns a string containing the file's information
char *read_file(const char *filename);

// initialises the streaming history
// returns:
//      a pointer to the created struct history
struct history *create_history(void);

// adds a stream to the end of the streaming history
// returns:
//      1 if successful, 0 otherwise
int append_stream(struct history *history, struct stream stream);

// frees the history
// returns: none
void free_history(struct history *history);

// returns a copy of the source string, essentially just implementing 
// the ability to assign strings
char *copy_string(const char *source);

// imports the streaming history from a json into struct history
// returns:
//      1 if successful, 0 otherwise
int import_file(struct history *history, const char *filename);

// turns an individual json entry into a struct stream
// returns:
//      1 if successful, 0 otherwise
int parse_stream(cJSON *entry, struct stream *stream);

// frees an individual stream
// returns: none
void free_stream(struct stream *stream);

// opens a supplied directory
// returns:
//      1 if successful, 0 otherwise
int import_directory(struct history *history, const char *dirname);

#endif