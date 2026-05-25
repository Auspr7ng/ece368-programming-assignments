#include "tree.h"

typedef struct Dim {
  int w;
  int h;
} Dim;

static Dim combine_dim(Dim a, Dim b, char cut) {
  Dim d;

  if (cut == 'V') {
    d.w = a.w + b.w;
    d.h = (a.h > b.h) ? a.h : b.h;
  } else {
    d.w = (a.w > b.w) ? a.w : b.w;
    d.h = a.h + b.h;
  }

  return d;
}

static bool is_cut(char type) {
  return type == 'V' || type == 'H';
}

static bool print_node(FILE *out, TreeInfo *T, int idx, bool with_dim, Dim d) {
  if (T->type[idx] == 'B') {
    if (with_dim)
      return fprintf(out, "%d(%d,%d)\n", T->block_id[idx], d.w, d.h) >= 0;
    return fprintf(out, "%d\n", T->block_id[idx]) >= 0;
  }

  if (with_dim)
    return fprintf(out, "%c(%d,%d)\n", T->type[idx], d.w, d.h) >= 0;
  return fprintf(out, "%c\n", T->type[idx]) >= 0;
}

static bool build_preorder(TreeNode *root, int *parent, TreeNode **preorder, int *preorder_len, int node_count) {
  TreeNode **stack = (TreeNode **)malloc((size_t)node_count * sizeof(*stack));
  if (!stack)
    return false;

  int top = 0;
  stack[top++] = root;
  *preorder_len = 0;

  while (top > 0) {
    TreeNode *curr = stack[--top];
    int idx = curr->idx;

    preorder[(*preorder_len)++] = curr;

    if (curr->right) {
      parent[curr->right->idx] = idx;
      stack[top++] = curr->right;
    }
    if (curr->left) {
      parent[curr->left->idx] = idx;
      stack[top++] = curr->left;
    }
  }

  free(stack);
  return true;
}

static void compute_subtree_dims(TreeInfo *T, TreeNode **preorder, int preorder_len, Dim *subtree) {
  for (int i = preorder_len - 1; i >= 0; --i) {
    TreeNode *curr = preorder[i];
    int idx = curr->idx;

    if (T->type[idx] == 'B') {
      subtree[idx].w = T->w[idx];
      subtree[idx].h = T->h[idx];
    } else {
      subtree[idx] = combine_dim(subtree[curr->left->idx], subtree[curr->right->idx], T->type[idx]);
    }
  }
}

static void compute_outside_dims(TreeNode *root, TreeInfo *T, TreeNode **preorder, int preorder_len, const int *parent, const Dim *subtree, Dim *outside) {
  int root_idx = root->idx;

  outside[root_idx].w = 0;
  outside[root_idx].h = 0;

  for (int i = 0; i < preorder_len; ++i) {
    TreeNode *curr = preorder[i];
    int idx = curr->idx;

    if (!is_cut(T->type[idx]) || !curr->left || !curr->right)
      continue;

    int left_idx = curr->left->idx;
    int right_idx = curr->right->idx;

    if (curr == root) {
      outside[left_idx] = subtree[right_idx];
      outside[right_idx] = subtree[left_idx];
    } else {
      int parent_idx = parent[idx];

      outside[left_idx] = combine_dim(subtree[right_idx], outside[idx], T->type[parent_idx]);
      outside[right_idx] = combine_dim(subtree[left_idx], outside[idx], T->type[parent_idx]);
    }
  }
}

bool output3(FILE *out, TreeNode *root, TreeInfo *T) {
  if (!out || !root || !T)
    return false;

  int node_count = T->node_count;
  int root_idx = root->idx;
  int left_root = root->left ? root->left->idx : -1;
  int right_root = root->right ? root->right->idx : -1;

  int *parent = (int *)malloc((size_t)node_count * sizeof(*parent));
  TreeNode **preorder =
      (TreeNode **)malloc((size_t)node_count * sizeof(*preorder));
  Dim *subtree = (Dim *)malloc((size_t)node_count * sizeof(*subtree));
  Dim *outside = (Dim *)malloc((size_t)node_count * sizeof(*outside));

  if (!parent || !preorder || !subtree || !outside) {
    free(outside);
    free(subtree);
    free(preorder);
    free(parent);
    return false;
  }

  for (int i = 0; i < node_count; ++i) {
    parent[i] = -1;
    subtree[i].w = 0;
    subtree[i].h = 0;
    outside[i].w = 0;
    outside[i].h = 0;
  }

  int preorder_len = 0;
  if (!build_preorder(root, parent, preorder, &preorder_len, node_count)) {
    free(outside);
    free(subtree);
    free(preorder);
    free(parent);
    return false;
  }

  compute_subtree_dims(T, preorder, preorder_len, subtree);
  compute_outside_dims(root, T, preorder, preorder_len, parent, subtree, outside);

  bool ok = true;
  for (int i = 0; i < preorder_len && ok; ++i) {
    int idx = preorder[i]->idx;

    if (idx == root_idx || idx == left_root || idx == right_root ||
        parent[idx] < 0) {
      ok = print_node(out, T, idx, false, (Dim){0, 0});
    } else {
      Dim rerooted =
          combine_dim(subtree[idx], outside[idx], T->type[parent[idx]]);
      ok = print_node(out, T, idx, true, rerooted);
    }
  }

  free(outside);
  free(subtree);
  free(preorder);
  free(parent);

  return ok;
}
