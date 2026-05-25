#include "tree.h"

bool output1(FILE *out, const TreeNode *node, const TreeInfo *T) {
    if (!out || !T) return false;

    const TreeNode **stack = NULL;
    int top = 0;
    int cap = 0;
    const TreeNode *curr = node;
    const TreeNode *prev = NULL;

    while (curr || top > 0) {
        if (curr) {
            if (top == cap) {
                int ncap = cap > 0 ? cap * 2 : 64;
                const TreeNode **nstk = (const TreeNode**)realloc(stack, (size_t)ncap * sizeof(*nstk));
                if (!nstk) {
                    free(stack);
                    return false;
                }
                stack = nstk;
                cap = ncap;
            }
            stack[top++] = curr;
            curr = curr->left;
        } else {
            const TreeNode *peek = stack[top - 1];
            if (peek->right && prev != peek->right) {
                curr = peek->right;
            } else {
                top--;

                int idx = peek->idx;
                char tp = T->type[idx];
                if (tp == 'B') {
                    if (fprintf(out, "%d(%d,%d)\n", T->block_id[idx], T->w[idx], T->h[idx]) < 0) {
                        free(stack);
                        return false;
                    }
                } else if (tp == 'H' || tp == 'V') {
                    if (fprintf(out, "%c\n", tp) < 0) {
                        free(stack);
                        return false;
                    }
                } else {
                    free(stack);
                    return false;
                }

                prev = peek;
            }
        }
    }

    free(stack);
    return true;
}
