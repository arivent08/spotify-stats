// stats.fm if it was good
// main.c

#include <stdio.h>

#include "streams.h"

int main(void) {
    struct history *history = create_history();

    if (history == NULL) {
        return 1;
    }
    
    if (!import_directory(history, "data/raw")) {
        free_history(history);
        return 1;
    }

    printf("Imported %zu streams.\n", history->count);

    free_history(history);
    return 0;
}