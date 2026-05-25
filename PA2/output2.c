#include "tree.h"

bool output2(FILE *out, const TreeNode *node, TreeInfo *T) {
    if (!T) return false;
    if (!node) return true;
    bool do_write = (out != NULL);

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
                    if (T->w[idx] <= 0 || T->h[idx] <= 0 || T->block_id[idx] <= 0) {
                        free(stack);
                        return false;
                    }
                    if (do_write) {
                        if (fprintf(out, "%d(%d,%d)\n", T->block_id[idx], T->w[idx], T->h[idx]) < 0) {
                            free(stack);
                            return false;
                        }
                    }
                } else if (tp == 'H' || tp == 'V') {
                    if (!peek->left || !peek->right) {
                        free(stack);
                        return false;
                    }

                    int li = peek->left->idx;
                    int ri = peek->right->idx;

                    if (tp == 'V') {
                        T->w[idx] = T->w[li] + T->w[ri];
                        T->h[idx] = (T->h[li] > T->h[ri]) ? T->h[li] : T->h[ri];
                    } else {
                        T->w[idx] = (T->w[li] > T->w[ri]) ? T->w[li] : T->w[ri];
                        T->h[idx] = T->h[li] + T->h[ri];
                    }

                    if (do_write) {
                        if (fprintf(out, "%c(%d,%d)\n", tp, T->w[idx], T->h[idx]) < 0) {
                            free(stack);
                            return false;
                        }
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
