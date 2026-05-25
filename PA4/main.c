#include "task1.h"
#include "task2.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {

  if (argc == 4 && strcmp(argv[1], "-b") == 0) {
    FILE *fin = fopen(argv[2], "rb");
    if (fin == NULL) {
      printf("-1\n");
      return EXIT_FAILURE;
    }
    FILE *fout = fopen(argv[3], "wb");
    if (fout == NULL) {
      fprintf(stderr, "Error: cannot open output file '%s'\n", argv[3]);
      fclose(fin);
      return EXIT_FAILURE;
    }
    int ok = build_mode(fin, fout);
    fclose(fin);
    fclose(fout);
    printf("%d\n", ok);
    return (ok == 1) ? EXIT_SUCCESS : EXIT_FAILURE;

  } else if (argc == 3 && strcmp(argv[1], "-e") == 0) {
    FILE *fin = fopen(argv[2], "rb");
    if (fin == NULL) {
      printf("-1,0,0\n");
      return EXIT_FAILURE;
    }
    int valid = check_mode(fin);
    fclose(fin);
    return (valid == 1) ? EXIT_SUCCESS : EXIT_FAILURE;

  } else {
    fprintf(stderr, "Error\n");
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
