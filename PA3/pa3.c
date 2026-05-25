#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "tree.h"

int main(int argc, char *argv[]) {
  if (argc != 6) {
    return EXIT_FAILURE;
  }

  char *in_name = argv[1];
  char *out1_name = argv[2];
  char *out2_name = argv[3];
  char *out3_name = argv[4];
  char *out4_name = argv[5];

  FILE *in = fopen(in_name, "r");
  if (!in)
    return EXIT_FAILURE;

  FILE *out1 = fopen(out1_name, "w");
  FILE *out2 = fopen(out2_name, "w");
  FILE *out3 = fopen(out3_name, "w");
  FILE *out4 = fopen(out4_name, "w");

  if (!out1 || !out2 || !out3 || !out4) {
    if (out1)
      fclose(out1);
    if (out2)
      fclose(out2);
    if (out3)
      fclose(out3);
    if (out4)
      fclose(out4);
    fclose(in);
    return EXIT_FAILURE;
  }

  TreeInfo T;
  if (!treeinfo_init(&T, 64, 64)) {
    fclose(out4);
    fclose(out3);
    fclose(out2);
    fclose(out1);
    fclose(in);
    return EXIT_FAILURE;
  }

  TreeNode *root = build_tree_postorder(in, &T);
  if (!root) {
    treeinfo_destroy(&T);
    fclose(out4);
    fclose(out3);
    fclose(out2);
    fclose(out1);
    fclose(in);
    return EXIT_FAILURE;
  }

  bool ok1 = output1(out1, root, &T);
  bool ok2 = output2(out2, root, &T);
  bool ok3 = output3(out3, root, &T);
  bool ok4 = output4(out4, root, &T);

  free_tree(root);
  treeinfo_destroy(&T);

  fclose(out4);
  fclose(out3);
  fclose(out2);
  fclose(out1);
  fclose(in);

  if (!ok1 || !ok2 || !ok3 || !ok4)
    return EXIT_FAILURE;
  return EXIT_SUCCESS;
}
