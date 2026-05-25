#include <stdio.h>
#include "pa5.h"

int write_path(const char *filename, Board *path, int path_len)
{
    FILE *fp;

    if (filename == NULL || path == NULL || path_len < 0) {
        return 0;
    }

    fp = fopen(filename, "w");
    if (fp == NULL) {
        return 0;
    }

    for (int index = 0; index < path_len; index++) {
        if (fprintf(fp, "(%d,%d)(%d,%d)\n", path[index].r1, path[index].c1, path[index].r2, path[index].c2) < 0) {
            fclose(fp);
            return 0;
        }
    }

    if (fclose(fp) != 0) {
        return 0;
    }

    return 1;
}

int write_turns(const char *filename, int *turns, int rows)
{
    FILE *fp;

    if (filename == NULL || turns == NULL || rows < 0) {
        return 0;
    }

    fp = fopen(filename, "w");
    if (fp == NULL) {
        return 0;
    }

    for (int row = 0; row < rows; row++) {
        if (fprintf(fp, "%d\n", turns[row]) < 0) {
            fclose(fp);
            return 0;
        }
    }

    if (fclose(fp) != 0) {
        return 0;
    }

    return 1;
}
