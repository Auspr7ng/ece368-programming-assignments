#include "tree.h"

static void assign_rec(TreeNode *node, TreeInfo *T, int x0, int y0) {
    if (!node) return;

    int idx = node->idx;
    T->x[idx] = x0;
    T->y[idx] = y0;

    char tp = T->type[idx];

    if (tp == 'B') {
        return;
    }

    if (!node->left || !node->right) return;

    int li = node->left->idx;
    int ri = node->right->idx;

    if (tp == 'V') {
        assign_rec(node->left, T, x0, y0);
        assign_rec(node->right, T, x0 + T->w[li], y0);
        return;
    }

    if (tp == 'H') {
        assign_rec(node->right, T, x0, y0);
        assign_rec(node->left, T, x0, y0 + T->h[ri]);
        return;
    }
}

bool output3(FILE *out, TreeNode *root, TreeInfo *T) {
    if (!out || !T) return false;
    if (!root) return true;

    assign_rec(root, T, 0, 0);

    for (int k = 0; k < T->nblocks; k++) {
        int idx = T->blocks_idx[k];
        if (T->type[idx] != 'B') return false ;

        if (fprintf(out, "%d((%d,%d)(%d,%d))\n", T->block_id[idx], T->w[idx], T->h[idx], T->x[idx], T->y[idx]) < 0) {
            return false;
        }
    }
    return true;
}
