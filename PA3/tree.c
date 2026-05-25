#include "tree.h"
#include <ctype.h>
#include <string.h>

static bool node_capacity(TreeInfo *T, int need) {
  if (need <= T->capacity)
    return true;

  int newcap = T->capacity > 0 ? T->capacity : 16;
  while (newcap < need)
    newcap *= 2;

  char *new_type = (char *)realloc(T->type, (size_t)newcap * sizeof(char));
  if (new_type)
    T->type = new_type;
  int *new_id = (int *)realloc(T->block_id, (size_t)newcap * sizeof(int));
  if (new_id)
    T->block_id = new_id;
  int *new_w = (int *)realloc(T->w, (size_t)newcap * sizeof(int));
  if (new_w)
    T->w = new_w;
  int *new_h = (int *)realloc(T->h, (size_t)newcap * sizeof(int));
  if (new_h)
    T->h = new_h;
  int *new_x = (int *)realloc(T->x, (size_t)newcap * sizeof(int));
  if (new_x)
    T->x = new_x;
  int *new_y = (int *)realloc(T->y, (size_t)newcap * sizeof(int));
  if (new_y)
    T->y = new_y;

  if (!new_type || !new_id || !new_w || !new_h || !new_x || !new_y) {
    return false;
  }

  // initialize
  for (int i = T->capacity; i < newcap; i++) {
    T->type[i] = '?';
    T->block_id[i] = -1;
    T->w[i] = 0;
    T->h[i] = 0;
    T->x[i] = 0;
    T->y[i] = 0;
  }

  T->capacity = newcap;
  return true;
}

static bool block_capacity(TreeInfo *T, int need) {
  if (need <= T->blocks_cap)
    return true;

  int newcap = T->blocks_cap > 0 ? T->blocks_cap : 16;
  while (newcap < need)
    newcap *= 2;

  int *new_arr = (int *)realloc(T->blocks_idx, (size_t)newcap * sizeof(int));
  if (!new_arr)
    return false;

  T->blocks_idx = new_arr;
  T->blocks_cap = newcap;
  return true;
}

bool treeinfo_init(TreeInfo *T, int init_cap_nodes, int init_cap_blocks) {
  if (!T)
    return false;
  memset(T, 0, sizeof(*T));

  if (init_cap_nodes < 1)
    init_cap_nodes = 16;
  if (init_cap_blocks < 1)
    init_cap_blocks = 16;

  T->capacity = 0;
  T->node_count = 0;

  T->type = NULL;
  T->block_id = NULL;
  T->w = NULL;
  T->h = NULL;
  T->x = NULL;
  T->y = NULL;

  T->blocks_cap = 0;
  T->nblocks = 0;
  T->blocks_idx = NULL;

  if (!node_capacity(T, init_cap_nodes))
    return false;
  if (!block_capacity(T, init_cap_blocks))
    return false;

  return true;
}

void treeinfo_destroy(TreeInfo *T) {
  if (!T)
    return;
  free(T->type);
  free(T->block_id);
  free(T->w);
  free(T->h);
  free(T->x);
  free(T->y);
  free(T->blocks_idx);
  memset(T, 0, sizeof(*T));
}

typedef struct ParsedLine {
  char type;
  int id;
  int w, h;
} ParsedLine;

static bool parse_line(char *s, ParsedLine *out) {
  if (!s || !out)
    return false;

  size_t len = strlen(s);
  while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r' || s[len - 1] == ' ' || s[len - 1] == '\t'))
    len--;

  if (len == 0)
    return false;

  if (len == 1 && (s[0] == 'H' || s[0] == 'V')) {
    out->type = s[0];
    out->id = -1;
    out->w = out->h = 0;
    return true;
  }

  int id = 0, w = 0, h = 0;
  int n = sscanf(s, "%d(%d,%d)", &id, &w, &h);
  if (n == 3 && id > 0 && w > 0 && h > 0) {
    out->type = 'B';
    out->id = id;
    out->w = w;
    out->h = h;
    return true;
  }
  return false;
}

static bool read_next_parsed(FILE *fp, ParsedLine *pl) {
  if (!fp)
    return false;

  char buf[256];
  while (fgets(buf, sizeof(buf), fp)) {
    // skip empty lines
    size_t len = strlen(buf);
    while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r' ||
                       buf[len - 1] == ' ' || buf[len - 1] == '\t'))
      len--;
    if (len == 0)
      continue;

    return parse_line(buf, pl);
  }
  return false;
}

static TreeNode *new_node(TreeInfo *T) {
  if (!T)
    return NULL;
  int idx = T->node_count;

  if (!node_capacity(T, idx + 1))
    return NULL;

  TreeNode *node = (TreeNode *)malloc(sizeof(TreeNode));
  if (!node)
    return NULL;

  node->idx = idx;
  node->left = NULL;
  node->right = NULL;

  // default 
  T->type[idx] = '?';
  T->block_id[idx] = -1;
  T->w[idx] = 0;
  T->h[idx] = 0;
  T->x[idx] = 0;
  T->y[idx] = 0;

  T->node_count++;
  return node;
}

TreeNode *build_tree_postorder(FILE *fp, TreeInfo *T) {
  if (!fp || !T)
    return NULL;

  int cap = 1024;
  TreeNode **stack = (TreeNode **)malloc(cap * sizeof(TreeNode *));
  if (!stack)
    return NULL;
  int top = 0;

  ParsedLine pl;
  while (read_next_parsed(fp, &pl)) {
    TreeNode *node = new_node(T);
    if (!node) {
      for (int i = 0; i < top; ++i) {
        free_tree(stack[i]);
      }
      free(stack);
      return NULL;
    }

    int idx = node->idx;

    if (pl.type == 'H' || pl.type == 'V') {
      T->type[idx] = pl.type;

      if (top < 2) {
        free_tree(node);
        for (int i = 0; i < top; ++i) {
          free_tree(stack[i]);
        }
        free(stack);
        return NULL;
      }

      TreeNode *right_child = stack[--top];
      TreeNode *left_child = stack[--top];

      node->left = left_child;
      node->right = right_child;

    } else if (pl.type == 'B') {
      T->type[idx] = 'B';
      T->block_id[idx] = pl.id;
      T->w[idx] = pl.w;
      T->h[idx] = pl.h;

      if (!block_capacity(T, T->nblocks + 1)) {
        free_tree(node);
        for (int i = 0; i < top; ++i)
          free_tree(stack[i]);
        free(stack);
        return NULL;
      }
      T->blocks_idx[T->nblocks++] = idx;
    } else {
      free_tree(node);
      for (int i = 0; i < top; ++i)
        free_tree(stack[i]);
      free(stack);
      return NULL;
    }

    if (top >= cap) {
      cap *= 2;
      TreeNode **new_stack =
          (TreeNode **)realloc(stack, cap * sizeof(TreeNode *));
      if (!new_stack) {
        free_tree(node);
        for (int i = 0; i < top; ++i)
          free_tree(stack[i]);
        free(stack);
        return NULL;
      }
      stack = new_stack;
    }
    stack[top++] = node;
  }

  if (top != 1) {
    for (int i = 0; i < top; ++i)
      free_tree(stack[i]);
    free(stack);
    return NULL;
  }

  TreeNode *root = stack[0];
  free(stack);
  return root;
}

void free_tree(TreeNode *root) {
  if (!root)
    return;

  int cap = 1024;
  TreeNode **stack = (TreeNode **)malloc(cap * sizeof(TreeNode *));
  if (!stack)
    return;
  int top = 0;

  stack[top++] = root;
  while (top > 0) {
    TreeNode *curr = stack[--top];
    if (curr->left) {
      if (top == cap) {
        cap *= 2;
        TreeNode **new_stack =
            (TreeNode **)realloc(stack, cap * sizeof(TreeNode *));
        if (new_stack)
          stack = new_stack;
      }
      if (top < cap)
        stack[top++] = curr->left;
    }
    if (curr->right) {
      if (top == cap) {
        cap *= 2;
        TreeNode **new_stack =
            (TreeNode **)realloc(stack, cap * sizeof(TreeNode *));
        if (new_stack)
          stack = new_stack;
      }
      if (top < cap)
        stack[top++] = curr->right;
    }
    free(curr);
  }
  free(stack);
}
