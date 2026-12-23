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
#include "utils.h"
#include "cli.h"

int main(int argc, char *argv[]) {
    struct command command;

    if (!parse_command(argc, argv, &command)) {
        printf("Invalid command.\n");
        return 1;
    }

    const char *type_names[] = {
        [SUMMARY] = "SUMMARY",
        [TOP] = "TOP",
        [EXCLUDE] = "EXCLUDE",
        [RESTORE] = "RESTORE",
        [EXCLUSIONS] = "EXCLUSIONS",
        [HELP] = "HELP"
    };

    const char *category_names[] = {
        [TRACKS] = "TRACKS",
        [ARTISTS] = "ARTISTS",
        [ALBUMS] = "ALBUMS"
    };

    const char *metric_names[] = {
        [STREAMS] = "STREAMS",
        [TIME] = "TIME"
    };

    printf("Type: %s\n", type_names[command.type]);
    printf("Category: %s\n", category_names[command.category]);
    printf("Metric: %s\n", metric_names[command.metric]);
    printf("Limit: %zu\n", command.limit);
    printf("Target: %s\n", 
        command.target == NULL ? "None" : command.target);

    return 0;
}