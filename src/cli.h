// cli.h
// Spotify Stats
// Author: Felix
//

#ifndef CLI_H
#define CLI_H

#include <stdlib.h>
#include "filter.h"

enum command_type {
    SUMMARY,
    TOP,
    EXCLUDE,
    RESTORE,
    EXCLUSIONS,
    HELP
};

enum ranking_category {
    TRACKS,
    ARTISTS,
    ALBUMS
};

enum ranking_metric {
    STREAMS,
    TIME
};

struct command {
    enum command_type type;
    enum ranking_category category;
    enum ranking_metric metric;
    size_t limit;
    struct filter filter;
    const char *target;
};

bool parse_command(int argc, char *argv[], struct command *command);

bool execute_command(const struct command *command);

#endif