#ifndef PA5_H
#define PA5_H

#include <stdio.h>
#include <stdlib.h>


typedef struct {
    int rows;
    int cols;
    char** grid;
} River;

typedef enum {
    HORIZONTAL,
    VERTICAL
} BoardType;

typedef struct {
    int r1, c1;
    int r2, c2;
    BoardType type;
} Board;

River *read_river(const char *filename);
void free_river(River *river);

Board *find_boards(River *river, int *num_boards);
Board *build_boards(River *river, int *num_boards);
Board build_board(int r1, int c1, int r2, int c2, BoardType type);

int write_path(const char *filename, Board *path, int path_len);
int write_turns(const char *filename, int *turns, int rows);

int shortest_path(River *river, int start_row, Board **path, int *path_len);
int compute_turns(River *river, int *turns);

#endif
