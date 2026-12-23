// cli.c
// Spotify Stats
// Author: Felix
//

#include <errno.h>
#include <string.h>

#include "cli.h"

// Static helper function prototypes

static bool parse_type(
    const char *argument,
    enum command_type *type
);

static bool parse_category(
    const char *argument,
    enum ranking_category *category
);

static bool parse_options(
    int argc,
    char *argv[],
    int start,
    struct command *command
);

static bool parse_metric(
    const char *argument,
    enum ranking_metric *metric
);

static bool parse_limit(const char *argument, size_t *limit);

static bool parse_min_duration(
    const char *argument,
    long long *min_duration
);

// Public functions

bool parse_command(int argc, char *argv[], struct command *command) {
    if (command == NULL) {
        return false;
    }

    struct command cmd = {
        .type = HELP,
        .category = TRACKS,
        .metric = STREAMS,
        .limit = 10
    };
    *command = cmd;

    if (argc <= 1) {
        return true;
    }
    if (!parse_type(argv[1], &command->type)) {
        return false;
    }

    if (command->type == TOP || command->type == EXCLUDE || command->type == RESTORE) {
        if (argc < 3) {
            return false;
        }
        if (!parse_category(argv[2], &command->category)) {
            return false;
        }
        if (command->category == ALBUMS && command->type != TOP) {
            return false;
        }
    }

    if (command->type == EXCLUDE || command->type == RESTORE) {
        if (argc != 4) {
            return false;
        }
        command->target = argv[3];
    }

    return true;
}

// Static helper functions

static bool parse_type(
    const char *argument,
    enum command_type *type
) {
    if (argument == NULL || type == NULL) {
        return false;
    }

    if (strcmp(argument, "summary") == 0) {
        *type = SUMMARY;
    } else if (strcmp(argument, "top") == 0) {
        *type = TOP;
    } else if (strcmp(argument, "exclude") == 0) {
        *type = EXCLUDE;
    } else if (strcmp(argument, "restore") == 0) {
        *type = RESTORE;
    } else if (strcmp(argument, "exclusions") == 0) {
        *type = EXCLUSIONS;
    } else if (strcmp(argument, "help") == 0) {
        *type = HELP;
    } else {
        return false;
    }

    return true;
}

static bool parse_category(
    const char *argument,
    enum ranking_category *category
) {
    if (argument == NULL || category == NULL) {
        return false;
    }

    if (strcmp(argument, "tracks") == 0 || strcmp(argument, "track") == 0) {
        *category = TRACKS;
    } else if (strcmp(argument, "artists") == 0 || strcmp(argument, "artist") == 0) {
        *category = ARTISTS;
    } else if (strcmp(argument, "albums") == 0 || strcmp(argument, "album") == 0) {
        *category = ALBUMS;
    } else {
        return false;
    }

    return true;
}

static bool parse_options(
    int argc,
    char *argv[],
    int start,
    struct command *command
) {
    if ((argc - start) % 2 != 0) {
        return false;
    }

    for (int i = start; i < argc; i += 2) {
        const char *flag = argv[i];
        const char *value = argv[i + 1];

        if (strcmp(flag, "--artist") == 0) {
            command->filter.artist = value;
        } else if (strcmp(flag, "--album") == 0) {
            command->filter.album = value;
        } else if (strcmp(flag, "--track") == 0) {
            command->filter.track_name = value;
        } else if (strcmp(flag, "--uri") == 0) {
            command->filter.track_uri = value;
        } else if (strcmp(flag, "--by") == 0) {
            if (!parse_metric(value, &command->metric)) {
                return false;
            }
        } else if (strcmp(flag, "--limit") == 0) {
            if (!parse_limit(value, &command->limit)) {
                return false;
            }
        } else if (strcmp(flag, "--min-duration") == 0) {
            if (!parse_min_duration(value, &command->filter.min_duration)) {
                return false;
            }
        } else {
            return false;
        }
    }

    return true;
}

static bool parse_metric(
    const char *argument,
    enum ranking_metric *metric
) {
    if (argument == NULL || metric == NULL) {
        return false;
    }

    if (strcmp(argument, "streams") == 0) {
        *metric = STREAMS;
    } else if (strcmp(argument, "time") == 0) {
        *metric = TIME;
    } else {
        return false;
    }

    return true;
}

static bool parse_limit(const char *argument, size_t *limit) {
    if (argument == NULL || limit == NULL) {
        return false;
    }
    
    char *end;
    errno = 0;
    long number = strtol(argument, &end, 10);
    if (errno == ERANGE) {
        return false;
    }

    if (end == argument) {
        return false;
    }
    if (*end != '\0') {
        return false;
    }
    if (number <= 0) {
        return false;
    }

    *limit = (size_t) number;

    return true;
}

static bool parse_min_duration(
    const char *argument,
    long long *min_duration
) {
    if (argument == NULL || min_duration == NULL) {
        return false;
    }
    
    char *end;
    errno = 0;
    long long number = strtoll(argument, &end, 10);
    if (errno == ERANGE) {
        return false;
    }

    if (end == argument) {
        return false;
    }
    if (*end != '\0') {
        return false;
    }
    if (number < 0) {
        return false;
    }

    *min_duration = number * 1000;

    return true;
}
