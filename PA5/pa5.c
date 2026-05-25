#include <stdio.h>
#include <stdlib.h>
#include "pa5.h"

int main(int argc, char **argv)
{
    River *river;
    int *turns;
    int best_turns = -1;
    int best_row = -1;
    Board *path = NULL;
    int path_len = 0;

    if (argc != 4) {
        return EXIT_FAILURE;
    }

    river = read_river(argv[1]);
    if (river == NULL) {
        return EXIT_FAILURE;
    }

    turns = malloc(river->rows * sizeof(*turns));
    if (turns == NULL) {
        free_river(river);
        return EXIT_FAILURE;
    }

    if (!compute_turns(river, turns)) {
        free(turns);
        free_river(river);
        return EXIT_FAILURE;
    }

    for (int row = 0; row < river->rows; row++) {
        if (best_row == -1 || turns[row] < best_turns) {
            best_turns = turns[row];
            best_row = row;
        }
    }

    if (shortest_path(river, best_row, &path, &path_len) != best_turns) {
        free(turns);
        free_river(river);
        return EXIT_FAILURE;
    }

    if (!write_path(argv[2], path, path_len) ||
        !write_turns(argv[3], turns, river->rows)) {
        free(path);
        free(turns);
        free_river(river);
        return EXIT_FAILURE;
    }

    free(path);
    free(turns);
    free_river(river);
    return EXIT_SUCCESS;
}
