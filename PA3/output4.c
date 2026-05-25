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

static bool is_cut(char type) { return type == 'V' || type == 'H'; }

static long area(Dim d) { return (long)d.w * (long)d.h; }

static TreeNode *copy_tree_nodes(TreeNode *root) {
  if (!root)
    return NULL;

  TreeNode *node = (TreeNode *)malloc(sizeof(*node));
  if (!node)
    return NULL;

  node->idx = root->idx;
  node->left = copy_tree_nodes(root->left);
  node->right = copy_tree_nodes(root->right);

  if ((root->left && !node->left) || (root->right && !node->right)) {
    free_tree(node);
    return NULL;
  }

  return node;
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

  return print_preorder(out, root->left, T) && print_preorder(out, root->right, T);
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

      outside[left_idx] =
          combine_dim(subtree[right_idx], outside[idx], T->type[parent_idx]);
      outside[right_idx] =
          combine_dim(subtree[left_idx], outside[idx], T->type[parent_idx]);
    }
  }
}

static bool append_path_node(TreeNode ***path, int *len, int *cap, TreeNode *node) {
  if (*len >= *cap) {
    int new_cap = (*cap == 0) ? 16 : *cap * 2;
    TreeNode **new_path =
        (TreeNode **)realloc(*path, (size_t)new_cap * sizeof(**path));
    if (!new_path)
      return false;
    *path = new_path;
    *cap = new_cap;
  }

  (*path)[(*len)++] = node;
  return true;
}

static bool find_path_to_idx(TreeNode *root, int target_idx, TreeNode ***path, int *len, int *cap) {
  if (!root)
    return false;

  if (!append_path_node(path, len, cap, root))
    return false;

  if (root->idx == target_idx)
    return true;

  if (find_path_to_idx(root->left, target_idx, path, len, cap) ||
      find_path_to_idx(root->right, target_idx, path, len, cap))
    return true;

  --(*len);
  return false;
}

static TreeNode *reroot_copy_at_node(TreeNode *root, int target_idx) {
  TreeNode *copy = copy_tree_nodes(root);
  if (!copy)
    return NULL;

  TreeNode **path = NULL;
  int path_len = 0;
  int path_cap = 0;

  if (!find_path_to_idx(copy, target_idx, &path, &path_len, &path_cap)) {
    free(path);
    free_tree(copy);
    return NULL;
  }

  TreeNode *final_root = copy;
  for (int i = 1; i < path_len - 1; ++i) {
    TreeNode *parent = path[i - 1];
    TreeNode *node = path[i];
    TreeNode *child = path[i + 1];

    TreeNode *other_child = (node->left == child) ? node->right : node->left;
    if (parent->left == node)
      parent->left = other_child;
    else
      parent->right = other_child;

    if (node->left == child)
      node->right = parent;
    else
      node->left = parent;

    final_root = node;
  }

  free(path);
  return final_root;
}

bool output4(FILE *out, TreeNode *root, TreeInfo *T) {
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

  long best_area = area(subtree[root_idx]);
  int best_idx = -1;

  for (int i = 0; i < preorder_len; ++i) {
    int idx = preorder[i]->idx;

    if (idx == root_idx || idx == left_root || idx == right_root ||
        parent[idx] < 0)
      continue;

    Dim rerooted = combine_dim(subtree[idx], outside[idx], T->type[parent[idx]]);
    long rerooted_area = area(rerooted);
    if (rerooted_area < best_area) {
      best_area = rerooted_area;
      best_idx = idx;
    }
  }

  bool ok = false;
  if (best_idx < 0) {
    ok = print_preorder(out, root, T);
  } else {
    TreeNode *rerooted = reroot_copy_at_node(root, best_idx);
    if (rerooted) {
      ok = print_preorder(out, rerooted, T);
      free_tree(rerooted);
    }
  }

  free(outside);
  free(subtree);
  free(preorder);
  free(parent);

  return ok;
}
