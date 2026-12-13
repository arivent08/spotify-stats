// stats.fm if it was good
// main.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cJSON.h"

#include "streams.h"

int main(void) {
    struct history *history = create_history();

    if (history == NULL) {
        return 1;
    }
    
    if (!import_file(history, "data/test.json")) {
        free_history(history);
        return 1;
    }

    printf("Imported %zu streams.\n", history->count);

    free_history(history);
    return 0;
}