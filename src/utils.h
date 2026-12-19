// utils.h
// Spotify Stats
// Author: Felix
//

#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>

// returns a copy of the source string, essentially just implementing 
// the ability to assign strings
char *copy_string(const char *source);

// reads a json file and returns a string containing the file's information
char *read_file(const char *filename, bool *not_found);

// writes into a json file and returns success/failure
bool write_file(const char *filename, const char *content);

#endif