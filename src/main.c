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
        printf("Error: Invalid command.\n");
        return 1;
    }

    if (!execute_command(&command)) {
        printf("Error: Could not execute command.\n");
        return 1;
    }

    return 0;
}