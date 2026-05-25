#ifndef TREE_H
#define TREE_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct TreeNode {
    int idx;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

typedef struct TreeInfo {
    int capacity;
    int node_count;

    char *type;
    int  *block_id;
    int  *w;
    int  *h;
    int  *x;
    int  *y;

    int  blocks_cap;
    int  nblocks;
    int *blocks_idx;
} TreeInfo;

bool treeinfo_init(TreeInfo *T, int init_cap_nodes, int init_cap_blocks);

void treeinfo_destroy(TreeInfo *T);

TreeNode* build_tree_preorder(FILE *fp, TreeInfo *T);

bool output1(FILE *out, const TreeNode *root, const TreeInfo *T);

bool output2(FILE *out, const TreeNode *root, TreeInfo *T);

bool output3(FILE *out, TreeNode *root, TreeInfo *T);

void free_tree(TreeNode *root);

#endif
