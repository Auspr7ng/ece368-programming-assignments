#include "task2.h"
#include "hbt.h"
#include <stdlib.h>

static Tnode *read_tree(FILE *fin, int *valid) {
  int key;
  unsigned char bits;

  if (fread(&key, sizeof(int), 1, fin) != 1) {
    *valid = 0;
    return NULL;
  }
  if (fread(&bits, sizeof(unsigned char), 1, fin) != 1) {
    *valid = 0;
    return NULL;
  }

  Tnode *node = (Tnode *)malloc(sizeof(Tnode));
  if (node == NULL) {
    *valid = 0;
    return NULL;
  }
  node->key = key;
  node->balance = 0;
  node->left = NULL;
  node->right = NULL;

  if ((bits & 0xFCU) != 0) {
    *valid = 0;
    free(node);
    return NULL;
  }

  int has_left = (bits >> 1) & 1;
  int has_right = bits & 1;

  if (has_left) {
    node->left = read_tree(fin, valid);
    if (!*valid) {
      free(node);
      return NULL;
    }
  }
  if (has_right) {
    node->right = read_tree(fin, valid);
    if (!*valid) {
      free(node);
      return NULL;
    }
  }
  return node;
}

static void free_tree(Tnode *root) {
  if (root == NULL)
    return;
  free_tree(root->left);
  free_tree(root->right);
  free(root);
}

static int check_bst_range(Tnode *n, long min_key, long max_key) {
  if (n == NULL)
    return 1;
  long k = n->key;
  if (k < min_key || k > max_key)
    return 0;
  return check_bst_range(n->left, min_key, k) &&
         check_bst_range(n->right, k, max_key);
}

static int check_balanced_height(Tnode *n) {
  if (n == NULL)
    return -1;
  int lh = check_balanced_height(n->left);
  if (lh == -2)
    return -2;
  int rh = check_balanced_height(n->right);
  if (rh == -2)
    return -2;
  int diff = lh - rh;
  if (diff < -1 || diff > 1)
    return -2;
  return 1 + (lh > rh ? lh : rh);
}

int check_mode(FILE *fin) {
  int peek = fgetc(fin);
  if (peek == EOF) {
    printf("1,1,1\n");
    return 1;
  }
  ungetc(peek, fin);

  int valid = 1;
  Tnode *root = read_tree(fin, &valid);

  if (!valid) {
    free_tree(root);
    printf("0,0,0\n");
    return 0;
  }

  if (fgetc(fin) != EOF) {
    free_tree(root);
    printf("0,0,0\n");
    return 0;
  }

  int v = 1;
  int b = check_bst_range(root, (long)HBT_MIN, (long)HBT_MAX);
  int h = (check_balanced_height(root) != -2) ? 1 : 0;

  free_tree(root);
  printf("%d,%d,%d\n", v, b, h);
  return 1;
}
