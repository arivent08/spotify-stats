// cli.c
// Spotify Stats
// Author: Felix
//

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "exclusions.h"
#include "filter.h"
#include "hash_table.h"
#include "output.h"
#include "stats.h"
#include "utils.h"

#include "cli.h"

struct prepared_history {
    struct history *original;
    struct history *filtered;
};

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

static bool is_valid_date(const char *date);

static bool is_leap_year(int year);

static bool is_valid_year(const char *year);

static bool execute_stats_command(const struct command *command);

static bool prepare_history(
    const struct filter *filter,
    struct prepared_history *prepared
);

static void free_prepared_history(struct prepared_history *prepared);

static bool execute_top_command(
    const struct history *history,
    const struct command *command
);

static struct ranking_entry *get_rankings(
    const struct history *history,
    const struct command *command,
    size_t *count
);

static bool execute_exclude_command(const struct command *command);

static bool execute_restore_command(const struct command *command);

static char *resolve_track_uri(
    const char *target,
    const struct hash_table *allowed_tracks,
    bool *cancelled
);

static size_t select_track(
    const struct ranking_entry *rankings,
    size_t count,
    bool *cancelled
);

static bool execute_exclusions_command(void);

static struct history *get_excluded_tracks(
    const struct history *history,
    const struct exclusions *exclusions
);

// Public functions

bool parse_command(int argc, char *argv[], struct command *command) {
    if (command == NULL) {
        return false;
    }

    *command = (struct command) {
        .type = HELP,
        .category = TRACKS,
        .metric = STREAMS,
        .limit = 10
    };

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

    // optional arguments
    if (command->type == TOP) {
        return parse_options(argc, argv, 3, command);
    }
    if (command->type == SUMMARY) {
        return parse_options(argc, argv, 2, command);
    }
    if (command->type == HELP || command->type == EXCLUSIONS) {
        return argc == 2;
    }

    return true;
}

bool execute_command(const struct command *command) {
    if (command == NULL) {
        return false;
    }

    if (command->type == SUMMARY || command->type == TOP) {
        return execute_stats_command(command);
    }

    if (command->type == EXCLUDE) {
        return execute_exclude_command(command);
    }

    if (command->type == RESTORE) {
        return execute_restore_command(command);
    }

    if (command->type == EXCLUSIONS) {
        return execute_exclusions_command();
    }

    if (command->type == HELP) {
        print_help();
        return true;
    }

    return false;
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
            if (command->type != TOP || !parse_metric(value, &command->metric)) {
                return false;
            }
        } else if (strcmp(flag, "--limit") == 0) {
            if (command->type != TOP || !parse_limit(value, &command->limit)) {
                return false;
            }
        } else if (strcmp(flag, "--min-duration") == 0) {
            if (!parse_min_duration(value, &command->filter.min_duration)) {
                return false;
            }
        } else if (strcmp(flag, "--from") == 0) {
            if (!is_valid_date(value)) {
                return false;
            }
            command->filter.start_date = value;
        } else if (strcmp(flag, "--to") == 0) {
            if (!is_valid_date(value)) {
                return false;
            }
            command->filter.end_date = value;
        } else if (strcmp(flag, "--year") == 0) {
            if (!is_valid_year(value)) {
                return false;
            }
            command->filter.year = value;
        } else {
            return false;
        }
    }

    if (command->filter.start_date != NULL &&
        command->filter.end_date != NULL &&
        strcmp(command->filter.start_date, command->filter.end_date) > 0) {
        return false;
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

    if (number > LLONG_MAX / 1000) {
        return false;
    }
    *min_duration = number * 1000;

    return true;
}

static bool is_valid_date(const char *date) {
    if (date == NULL) {
        return false;
    }

    if (strlen(date) != DATE_LENGTH) {
        return false;
    }

    for (int i = 0; i < DATE_LENGTH; i++) {
        if (i == 4 || i == 7) {
            if (date[i] != '-' /* && date[i] != '.' && date[i] != '/' */) {
                return false;
            }
        } else {
            if (!isdigit((unsigned char) date[i])) {
                return false;
            }
        }
    }

    int year = atoi(date);
    int month = atoi(date + 5);
    int day = atoi(date + 8);

    if (year < 1) {
        return false;
    }
    if (month < 1 || month > 12) {
        return false;
    }
    int days_per_month[12] = {
        31, 28 + is_leap_year(year), 31, 30, 
        31, 30, 31, 31, 30, 31, 30, 31
    };

    if (day < 1 || day > days_per_month[month - 1]) {
        return false;
    }

    return true;
}

static bool is_leap_year(int year) {
    if (year % 400 == 0) {
        return true;
    }

    if (year % 100 == 0) {
        return false;
    }

    if (year % 4 == 0) {
        return true;
    }

    return false;
}

static bool is_valid_year(const char *year) {
    if (year == NULL) {
        return false;
    }
    
    if (strlen(year) != YEAR_LENGTH) {
        return false;
    }

    for (int i = 0; i < YEAR_LENGTH; i++) {
        if (!isdigit((unsigned char) year[i])) {
            return false;
        }
    }

    int numeric_year = atoi(year);
    if (numeric_year < 1) {
        return false;
    }

    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Executing commands
////////////////////////////////////////////////////////////////////////////////

static bool execute_stats_command(const struct command *command) {
    if (command == NULL) {
        return false;
    }
    
    struct prepared_history prepared = {0};
    if (!prepare_history(&command->filter, &prepared)) {
        return false;
    }
    struct history *history = prepared.filtered;

    bool success = false;
    if (command->type == SUMMARY) {
        success = print_summary(history, &command->filter);
    }
    if (command->type == TOP) {
        success = execute_top_command(history, command);
    }

    free_prepared_history(&prepared);
    
    return success;
}

static bool prepare_history(
    const struct filter *filter,
    struct prepared_history *prepared
) {
    if (filter == NULL || prepared == NULL) {
        return false;
    }
    
    struct history *history = create_history();
    if (history == NULL) {
        printf("Error: could not create history.\n");
        return false;
    }

    if (!import_directory(history, RAW_HISTORY_PATH)) {
        printf("Error: failed to import streaming history.\n");
        free_history(history);
        return false;
    }

    printf("Imported %zu streams.\n", history->count);

    struct exclusions *exclusions = load_exclusions(EXCLUSIONS_PATH);
    if (exclusions == NULL) {
        printf("Error: could not load exclusions.\n");
        free_history(history);
        return false;
    }

    struct history *cleaned = apply_exclusions(history, exclusions);
    free_exclusions(exclusions);
    if (cleaned == NULL) {
        free_history(history);
        return false;
    }

    struct history *filtered = filter_history(cleaned, filter);
    free_history(cleaned);
    if (filtered == NULL) {
        free_history(history);
        return false;
    }

    prepared->original = history;
    prepared->filtered = filtered;

    return true;
}

static void free_prepared_history(struct prepared_history *prepared) {
    free_history(prepared->filtered);
    free_history(prepared->original);
}

static bool execute_top_command(
    const struct history *history,
    const struct command *command
) {
    if (history == NULL || command == NULL) {
        return false;
    }

    if (history->count == 0) {
        printf("No matching streams.\n");
        return true;
    }

    size_t count;
    struct ranking_entry *rankings = get_rankings(history, command, &count);

    if (rankings == NULL) {
        return false;
    }

    size_t limit = command->limit < count ? command->limit : count;

    print_rankings(rankings, command, limit);
    free(rankings);

    return true;
}

static struct ranking_entry *get_rankings(
    const struct history *history,
    const struct command *command,
    size_t *count
) {
    if (history == NULL || command == NULL || count == NULL) {
        return NULL;
    }

    if (command->metric == STREAMS) {
        if (command->category == TRACKS) {
            return rank_tracks_by_streams(history, count);
        }
        if (command->category == ARTISTS) {
            return rank_artists_by_streams(history, count);
        }
        if (command->category == ALBUMS) {
            return rank_albums_by_streams(history, count);
        }
    }

    if (command->metric == TIME) {
        if (command->category == TRACKS) {
            return rank_tracks_by_time(history, count);
        }
        if (command->category == ARTISTS) {
            return rank_artists_by_time(history, count);
        }
        if (command->category == ALBUMS) {
            return rank_albums_by_time(history, count);
        }
    }

    return NULL;
}

static bool execute_exclude_command(const struct command *command) {
    if (command == NULL) {
        return false;
    }
    
    struct exclusions * exclusions = load_exclusions(EXCLUSIONS_PATH);
    if (exclusions == NULL) {
        return false;
    }

    bool success = false;
    if (command->category == TRACKS) {
        bool cancelled = false;
        char *uri = resolve_track_uri(command->target, NULL, &cancelled);

        if (cancelled) {
            free(uri);
            free_exclusions(exclusions);
            return true;
        }

        if (uri != NULL) {
            success = exclude_track(exclusions, uri);
        }

        free(uri);
    }
    if (command->category == ARTISTS) {
        success = exclude_artist(exclusions, command->target);
    }

    if (!success) {
        free_exclusions(exclusions);
        return false;
    }

    success = save_exclusions(exclusions, EXCLUSIONS_PATH);

    if (success) {
        printf(LAVENDER "Successfully excluded: %s\n" RESET, command->target);
    }

    free_exclusions(exclusions);
    return success;
}

static bool execute_restore_command(const struct command *command) {
    if (command == NULL) {
        return false;
    }
    
    struct exclusions * exclusions = load_exclusions(EXCLUSIONS_PATH);
    if (exclusions == NULL) {
        return false;
    }

    bool success = false;
    if (command->category == TRACKS) {
        bool cancelled = false;
        char *uri = resolve_track_uri(command->target, exclusions->tracks, &cancelled);

        if (cancelled) {
            free(uri);
            free_exclusions(exclusions);
            return true;
        }

        if (uri != NULL) {
            success = restore_track(exclusions, uri);
        }

        free(uri);
    }
    if (command->category == ARTISTS) {
        success = restore_artist(exclusions, command->target);
    }

    if (!success) {
        free_exclusions(exclusions);
        return false;
    }

    success = save_exclusions(exclusions, EXCLUSIONS_PATH);

    if (success) {
        printf(LAVENDER "Successfully restored: %s\n" RESET, command->target);
    }

    free_exclusions(exclusions);
    return success;
}

static char *resolve_track_uri(
    const char *target,
    const struct hash_table *allowed_tracks,
    bool *cancelled
) {
    if (target == NULL) {
        return NULL;
    }
    
    if (strncmp(target, "spotify:track:", 14) == 0) {
        if (allowed_tracks != NULL && !hash_table_contains(allowed_tracks, target)) {
            printf("This track is not currently excluded.\n");
            return NULL;
        }
        return copy_string(target);
    }

    struct history *history = create_history();
    if (history == NULL) {
        return NULL;
    }

    if (!import_directory(history, RAW_HISTORY_PATH)) {
        free_history(history);
        return NULL;
    }

    struct filter filter = {
        .track_name = target
    };

    struct history *matches = filter_history(history, &filter);
    if (matches == NULL) {
        free_history(history);
        return NULL;
    }

    if (matches->count == 0) {
        printf("No matching tracks found.\n");
        free_history(matches);
        free_history(history);
        return NULL;
    }
    
    size_t count;
    struct ranking_entry *rankings = rank_tracks_by_streams(matches, &count);
    if (rankings == NULL) {
        free_history(matches);
        free_history(history);
        return NULL;
    }

    if (allowed_tracks != NULL) {
        size_t kept = 0;
        for (size_t i = 0; i < count; i++) {
            if (hash_table_contains(allowed_tracks, rankings[i].key)) {
                rankings[kept] = rankings[i];
                kept++;
            }
        }
        count = kept;
    }

    if (count == 0) {
        printf("No matching excluded tracks found.\n");
        free(rankings);
        free_history(matches);
        free_history(history);
        return NULL;
    }

    char *uri = NULL;
    if (count == 1) {
        uri = copy_string(rankings[0].key);
    } else {
        size_t selection = select_track(rankings, count, cancelled);
        if (selection != 0) {
            uri = copy_string(rankings[selection - 1].key);
        }
    }

    free(rankings);
    free_history(matches);
    free_history(history);
    return uri;
}

static size_t select_track(
    const struct ranking_entry *rankings,
    size_t count,
    bool *cancelled
) {
    if (rankings == NULL || cancelled == NULL) {
        return 0;
    }
    *cancelled = false;

    printf("Multiple matching tracks found:\n");

    for (size_t i = 0; i < count; i++) {
        const struct stream *stream = rankings[i].stats.representative;

        printf("\n%2zu. %s\n" "    %s | %s | %zu streams\n",
            i + 1,
            stream->track,
            stream->artist,
            stream->album,
            rankings[i].stats.streams
        );
    }

    printf("\n0. Cancel\n");
    printf("Select a track (0-%zu): ", count);

    char input[64];

    if (fgets(input, sizeof(input), stdin) == NULL) {
        printf("Error: invalid input.\n");
        return 0;
    }

    input[strcspn(input, "\n")] = '\0';

    if (strcmp(input, "0") == 0) {
        printf(LAVENDER "Cancelled.\n" RESET);
        *cancelled = true;
        return 0;
    }

    size_t input_num;

    if (!parse_limit(input, &input_num) || input_num > count) {
        printf("Error: invalid selection.\n");
        return 0;
    }

    return input_num;
}

static bool execute_exclusions_command(void) {
    struct exclusions *exclusions = load_exclusions(EXCLUSIONS_PATH);
    if (exclusions == NULL) {
        return false;
    }

    struct history *history = create_history();
    if (history == NULL) {
        free_exclusions(exclusions);
        return false;
    }

    if (!import_directory(history, RAW_HISTORY_PATH)) {
        free_history(history);
        free_exclusions(exclusions);
        return false;
    }

    struct history *excluded = get_excluded_tracks(history, exclusions);
    if (excluded == NULL) {
        free_history(history);
        free_exclusions(exclusions);
        return false;
    }

    size_t count;
    struct ranking_entry *rankings = rank_tracks_by_streams(excluded, &count);
    if (rankings == NULL && excluded->count != 0) {
        free_history(excluded);
        free_history(history);
        free_exclusions(exclusions);
        return false;
    }

    print_exclusions(exclusions, rankings, count);

    free(rankings);
    free_history(excluded);
    free_history(history);
    free_exclusions(exclusions);
    return true;
}

static struct history *get_excluded_tracks(
    const struct history *history,
    const struct exclusions *exclusions
) {
    struct history *excluded = create_history();
    if (excluded == NULL) {
        return NULL;
    }
    excluded->owns_strings = false;

    for (size_t i = 0; i < history->count; i++) {
        if (hash_table_contains(exclusions->tracks, history->streams[i].uri)) {
            if (!append_stream(excluded, history->streams[i])) {
                free_history(excluded);
                return NULL;
            }
        }
    }

    return excluded;
}
