#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "tree.h"

int main(int argc, char *argv[]) {
    if (argc != 5) {
        return EXIT_FAILURE;
    }

    const char *in_name  = argv[1];
    const char *out1_name = argv[2];
    const char *out2_name = argv[3];
    const char *out3_name = argv[4];

    FILE *in = fopen(in_name, "r");
    if (!in) return EXIT_FAILURE;

    FILE *out1 = fopen(out1_name, "w");
    FILE *out2 = fopen(out2_name, "w");
    FILE *out3 = fopen(out3_name, "w");
    if (!out1 || !out2 || !out3) {
        if (out3) fclose(out3);
        if (out2) fclose(out2);
        if (out1) fclose(out1);
        fclose(in);
        return EXIT_FAILURE;
    }

    TreeInfo T;
    if (!treeinfo_init(&T, 64, 64)) {
        if (out3) fclose(out3);
        if (out2) fclose(out2);
        if (out1) fclose(out1);
        fclose(in);
        return EXIT_FAILURE;
    }

    TreeNode *root = build_tree_preorder(in, &T);
    if (!root) {
        treeinfo_destroy(&T);
        if (out3) fclose(out3);
        if (out2) fclose(out2);
        if (out1) fclose(out1);
        fclose(in);
        return EXIT_FAILURE;
    }

    // Output file 1
    bool ok1 = output1(out1, root, &T);
    bool ok2 = output2(out2, root, &T);
    bool ok3 = ok2 ? output3(out3, root, &T) : false;

    free_tree(root);
    treeinfo_destroy(&T);

    if (out3) fclose(out3);
    if (out2) fclose(out2);
    if (out1) fclose(out1);
    fclose(in);

    if (!ok1 || !ok2 || !ok3) return EXIT_FAILURE;
    return EXIT_SUCCESS;
}
