#include <stdio.h>
#include <stdlib.h>
#include "pa5.h"

Board build_board(int r1, int c1, int r2, int c2, BoardType type)
{
    Board board;
    board.r1 = r1;
    board.c1 = c1;
    board.r2 = r2;
    board.c2 = c2;
    board.type = type;
    return board;
}

River *read_river(const char *filename){
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    River *river = malloc(sizeof(*river));
    if (river == NULL) {
        fclose(fp);
        return NULL;
    }

    if (fscanf(fp, "%d %d", &river->rows, &river->cols) != 2 ||
        river->rows < 2 || river->cols < 1) {
        fclose(fp);
        free(river);
        return NULL;
    }

    river->grid = malloc((river->rows - 1) * sizeof(*(river->grid)));
    if (river->grid == NULL) {
        fclose(fp);
        free(river);
        return NULL;
    }

    for (int row = 0; row < river->rows - 1; row++) {
        river->grid[row] = malloc((river->cols + 1) * sizeof(*(river->grid[row])));
        if (river->grid[row] == NULL) {
            for (int prev = 0; prev < row; prev++) {
                free(river->grid[prev]);
            }
            free(river->grid);
            free(river);
            fclose(fp);
            return NULL;
        }

        for (int col = 0; col < river->cols; col++) {
            if (fscanf(fp, " %c", &river->grid[row][col]) != 1 ||
                (river->grid[row][col] != '0' && river->grid[row][col] != '1')) {
                for (int prev = 0; prev <= row; prev++) {
                    free(river->grid[prev]);
                }
                free(river->grid);
                free(river);
                fclose(fp);
                return NULL;
            }
        }
        river->grid[row][river->cols] = '\0';
    }

    fclose(fp);
    return river;
}

void free_river(River *river){
    if (river == NULL) {
        return;
    }

    if (river->grid != NULL) {
        for (int row = 0; row < river->rows - 1; row++) {
            free(river->grid[row]);
        }
        free(river->grid);
    }

    free(river);
}

Board *find_boards(River *river, int *num_boards){
    int count = 0;
    Board *boards = NULL;

    if (num_boards == NULL) {
        return NULL;
    }
    *num_boards = 0;

    if (river == NULL || river->grid == NULL) {
        return NULL;
    }

    for (int row = 0; row < river->rows - 1; row++) {
        for (int col = 0; col < river->cols; col++) {
            if (river->grid[row][col] == '1') {
                count++;
            }
        }
    }

    if (count == 0) {
        return NULL;
    }

    boards = malloc(count * sizeof(*boards));
    if (boards == NULL) {
        return NULL;
    }

    int index = 0;
    for (int row = 0; row < river->rows - 1; row++) {
        for (int col = 0; col < river->cols; col++) {
            if (river->grid[row][col] == '1') {
                boards[index] = build_board(row, col, row + 1, col, VERTICAL);
                index++;
            }
        }
    }

    *num_boards = count;
    return boards;
}

Board *build_boards(River *river, int *num_boards){
    int count;
    int index = 0;
    Board *boards;

    if (num_boards == NULL) {
        return NULL;
    }
    *num_boards = 0;

    if (river == NULL) {
        return NULL;
    }

    count = (river->rows - 1) * river->cols + river->rows * (river->cols + 1);
    boards = malloc(count * sizeof(*boards));
    if (boards == NULL) {
        return NULL;
    }

    for (int row = 0; row < river->rows - 1; row++) {
        for (int col = 0; col < river->cols; col++) {
            boards[index] = build_board(row, col, row + 1, col, VERTICAL);
            index++;
        }
    }

    for (int row = 0; row < river->rows; row++) {
        for (int col = -1; col < river->cols; col++) {
            boards[index] = build_board(row, col, row, col + 1, HORIZONTAL);
            index++;
        }
    }

    *num_boards = count;
    return boards;
}
