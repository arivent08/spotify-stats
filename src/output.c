// output.c
// Spotify Stats
// Author: Felix
//

#include <stdio.h>
#include <stdlib.h>

#include "exclusions.h"
#include "hash_table.h"
#include "output.h"
#include "streams.h"

// Static helper function prototypes

static void print_summary_header(const struct filter *filter);

// Public functions

bool print_summary(
    const struct history *history,
    const struct filter *filter
) {
    size_t tracks, artists, albums;

    // do something about a null filter pointer

    if (!unique_track_count(history, &tracks) ||
        (filter->artist == NULL && !unique_artist_count(history, &artists)) ||
        !unique_album_count(history, &albums)) {
        return false;
    }
    
    print_summary_header(filter);

    printf("%-26s %zu\n", "Total streams:", history->count);
    long long total_time = total_listening_time(history);
    printf("%-26s %.0f min / %.0f hours / %.0f days\n", "Total listening time:",
        total_time / 60000.0, total_time / 60000.0 / 60, total_time / 60000.0 / 60 / 24);
    printf("%-26s %.1f sec\n", "Average stream duration:",
        average_stream_duration(history) / 1000.0);

    printf("\n");

    printf("%-26s %zu\n", "Unique tracks:", tracks);
    if (filter->artist == NULL) {
        printf("%-26s %zu\n", "Unique artists:", artists);
    }
    printf("%-26s %zu\n", "Unique albums:", albums);

    printf("\n----------------------------------------\n\n");

    const struct stream *longest = longest_stream(history);

    printf("\033[38;2;190;181;255mLongest Stream\033[0m\n\n");

    if (longest != NULL) {
        printf("%-26s %s\n", "Track:", longest->track);
        if (filter->artist == NULL) {
            printf("%-26s %s\n", "Artist:", longest->artist);
        }
        int sec = longest->ms_played / 1000;
        printf("%-26s %d:%02d\n", "Duration:", sec / 60, sec % 60);
    } else {
        printf("No matching streams.\n");
    }

    printf("\n");

    return true;
}

void print_rankings(
    const struct ranking_entry *rankings,
    const struct command *command,
    size_t count
) {
    if (rankings == NULL || command == NULL || count == 0) {
        return;
    }

    const struct filter *filter = &command->filter;

    // Determine ranking title and column header
    const char *title;
    const char *column_header;

    if (command->category == TRACKS) {
        title = "Top Tracks";
        column_header = "Track";
    } else if (command->category == ARTISTS) {
        title = "Top Artists";
        column_header = "Artist";
    } else if (command->category == ALBUMS) {
        title = "Top Albums";
        column_header = "Album";
    } else {
        return;
    }

    bool show_artist = command->category != ARTISTS &&
                       filter->artist == NULL;

    // Print heading
    printf("\n" LAVENDER "%s", title);

    if (filter->artist != NULL) {
        printf(" | %s", filter->artist);
    }
    if (filter->album != NULL) {
        printf(" | %s", filter->album);
    }
    if (filter->track_name != NULL) {
        printf(" | %s", filter->track_name);
    }
    if (filter->track_uri != NULL) {
        printf(" | %s", filter->track_uri);
    }
    if (filter->year != NULL) {
        printf(" | %s", filter->year);
    }

    // Print date range
    if (filter->start_date != NULL) {
        printf(" | %s", filter->start_date);

        if (filter->end_date != NULL) {
            printf(" to %s", filter->end_date);
        } else {
            printf(" onwards");
        }
    } else if (filter->end_date != NULL) {
        printf(" | Through %s", filter->end_date);
    } else if (filter->year == NULL) {
        printf(" | All Time");
    }

    printf(RESET "\n");

    // Print ranking specifications
    printf("Ranked by %s",
        command->metric == STREAMS ? "streams" : "listening time");

    if (filter->min_duration > 0) {
        printf(" | Minimum duration: %lld sec",
            filter->min_duration / 1000);
    }

    printf("\n\n");

    // Print column headings
    printf("%3s  %-40s", "#", column_header);

    if (show_artist) {
        printf(" %-24s", "Artist");
    }

    printf(" %8s %10s\n", "Streams", "Minutes");

    // Print divider
    int width = show_artist ? 90 : 65;

    for (int i = 0; i < width; i++) {
        printf("-");
    }
    printf("\n");

    // Print rankings
    for (size_t i = 0; i < count; i++) {
        const struct stream *stream =
            rankings[i].stats.representative;

        const char *name;

        if (command->category == TRACKS) {
            name = stream->track;
        } else if (command->category == ARTISTS) {
            name = stream->artist;
        } else {
            name = stream->album;
        }

        printf(LAVENDER "%3zu" RESET "  %-40s", i + 1, name);

        if (show_artist) {
            printf(" %-24s", stream->artist);
        }

        printf(" %8zu %10.0f\n",
            rankings[i].stats.streams,
            rankings[i].stats.total_time / 60000.0);
    }

    printf("\n");
}

void print_exclusions(
    const struct exclusions *exclusions,
    const struct ranking_entry *rankings,
    size_t count
) {
    printf(LAVENDER "\nExcluded Tracks (%zu)\n" RESET,
        exclusions->tracks->count);
    printf("--------------------------------------------------\n");

    if (exclusions->tracks->count == 0) {
        printf("No excluded tracks.\n");
    }

    for (size_t i = 0; i < count; i++) {
        const struct stream *stream =
            rankings[i].stats.representative;

        printf(LAVENDER "%2zu." RESET " %s\n",
            i + 1, stream->track);

        printf("    %s | %zu streams | %.0f min\n\n",
            stream->artist,
            rankings[i].stats.streams,
            rankings[i].stats.total_time / 60000.0);
    }

    printf(LAVENDER "\nExcluded Artists (%zu)\n" RESET,
        exclusions->artists->count);
    printf("--------------------------------------------------\n");

    if (exclusions->artists->count == 0) {
        printf("No excluded artists.\n");
    }

    size_t number = 1;
    for (size_t i = 0; i < exclusions->artists->capacity; i++) {
        const struct hash_node *curr =
            exclusions->artists->buckets[i];

        while (curr != NULL) {
            printf(LAVENDER "%2zu." RESET " %s\n",
                number, curr->key);

            number++;
            curr = curr->next;
        }
    }

    printf("\n");
}

void print_help(void) {
    printf(LAVENDER "\nSpotify Stats | Command Reference\n" RESET);
    printf("------------------------------------------------------------\n\n");

    printf(LAVENDER "Statistics\n" RESET);
    printf("  summary [options]\n");
    printf("  top <tracks|artists|albums> [options]\n");

    printf(LAVENDER "\nExclusions\n" RESET);
    printf("  exclude <track|artist> <target>\n");
    printf("  restore <track|artist> <target>\n");
    printf("  exclusions\n");

    printf(LAVENDER "\nFilters\n" RESET);
    printf("  %-26s %s\n", "--artist <name>", "--year <YYYY>");
    printf("  %-26s %s\n", "--album <name>", "--from <date>");
    printf("  %-26s %s\n", "--track <name>", "--to <date>");
    printf("  %-26s %s\n", "--uri <uri>", "--min-duration <sec>");

    printf(LAVENDER "\nRanking Options\n" RESET);
    printf("  %-26s %s\n", "--by <streams|time>", "--limit <n>");
    printf("  %-26s %s\n", "Default: streams", "Default: 10");

    printf("\n------------------------------------------------------------\n");

    printf("\n");
    printf("Prefix commands with ./spotify.\n");
    printf("Dates use YYYY-MM-DD (inclusive).\n");
    printf("Quote names containing spaces.\n");
    printf("Track exclusions accept names or Spotify track URIs.\n");
    printf("Ranking options are only available for top.\n");
    printf("Run ./spotify help to display this reference.\n\n");
}

// Static helper functions

static void print_summary_header(const struct filter *filter) {
    printf(LAVENDER "Listening Summary");
    if (filter->artist != NULL) {
        printf(" | %s", filter->artist);
    }
    if (filter->track_name != NULL) {
        printf(" | %s", filter->track_name);
    }
    if (filter->track_uri != NULL) {
        printf(" | %s", filter->track_uri);
    }
    if (filter->year != NULL) {
        printf(" | %s", filter->year);
    }
    printf(RESET "\n----------------------------------------\n\n");
}
