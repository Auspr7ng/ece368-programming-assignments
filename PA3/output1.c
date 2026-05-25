#include "tree.h"

static TreeNode *copy_tree_nodes(TreeNode *root) {
  if (!root)
    return NULL;
  TreeNode *n = (TreeNode *)malloc(sizeof(TreeNode));
  if (!n)
    return NULL;
  n->idx = root->idx;
  n->left = copy_tree_nodes(root->left);
  n->right = copy_tree_nodes(root->right);
  return n;
}

static bool print_preorder(FILE *out, TreeNode *root, TreeInfo *T) {
  if (!root)
    return true;
  int idx = root->idx;
  if (T->type[idx] == 'B') {
    if (fprintf(out, "%d(%d,%d)\n", T->block_id[idx], T->w[idx], T->h[idx]) < 0)
      return false;
  } else {
    if (fprintf(out, "%c\n", T->type[idx]) < 0)
      return false;
  }
  if (!print_preorder(out, root->left, T))
    return false;
  if (!print_preorder(out, root->right, T))
    return false;
  return true;
}

bool output1(FILE *out, TreeNode *root, TreeInfo *T) {
  if (!out || !T)
    return false;
  if (!root)
    return true;

  TreeNode *copy = copy_tree_nodes(root);
  if (!copy)
    return false;

  int cap = 10000;
  TreeNode **path = (TreeNode **)malloc(cap * sizeof(TreeNode *));
  if (!path) {
    free_tree(copy);
    return false;
  }

  int path_len = 0;
  TreeNode *curr = copy;
  bool go_left = true; // Output 1: alternately L, R, L, R...
  while (curr) {
    if (path_len >= cap) {
      cap *= 2;
      TreeNode **new_path =
          (TreeNode **)realloc(path, cap * sizeof(TreeNode *));
      if (!new_path) {
        free(path);
        free_tree(copy);
        return false;
      }
      path = new_path;
    }
    path[path_len++] = curr;
    if (go_left)
      curr = curr->left;
    else
      curr = curr->right;
    go_left = !go_left;
  }

  TreeNode *final_root = copy;
  for (int i = 1; i < path_len - 1; i++) {
    TreeNode *P = path[i - 1];
    TreeNode *N = path[i];
    TreeNode *C = path[i + 1];

    TreeNode *o_n = (N->left == C) ? N->right : N->left;
    if (P->left == N)
      P->left = o_n;
    else
      P->right = o_n;

    if (N->left == C)
      N->right = P;
    else
      N->left = P;

    final_root = N;
  }

  bool ok = print_preorder(out, final_root, T);

  free(path);
  free_tree(final_root);
  return ok;
}
