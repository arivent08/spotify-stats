// output.h
// Spotify Stats
// Author: Felix
//

#ifndef OUTPUT_H
#define OUTPUT_H

#include <stdbool.h>
#include "streams.h"
#include "cli.h"
#include "filter.h"
#include "stats.h"

#define LAVENDER "\033[38;2;190;181;255m"
#define RESET "\033[0m"

bool print_summary(
    const struct history *history,
    const struct filter *filter
);

void print_rankings(
    const struct ranking_entry *rankings,
    const struct command *command,
    size_t count
);

void print_exclusions(
    const struct exclusions *exclusions,
    const struct ranking_entry *rankings,
    size_t count
);

void print_help(void);

#endif