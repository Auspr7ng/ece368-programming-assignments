#include "task1.h"
#include <stdlib.h>

static Tnode *rotate_right(Tnode *y) {
  Tnode *x = y->left;
  Tnode *T2 = x->right;
  x->right = y;
  y->left = T2;
  return x;
}

static Tnode *rotate_left(Tnode *x) {
  Tnode *y = x->right;
  Tnode *T2 = y->left;
  y->left = x;
  x->right = T2;
  return y;
}

static Tnode *rebalance_left_insert(Tnode *n) {
  Tnode *left = n->left;

  if (left->balance >= 0) {
    n = rotate_right(n);
    n->balance = 0;
    n->right->balance = 0;
    return n;
  }

  Tnode *mid = left->right;
  int mid_balance = mid->balance;
  n->left = rotate_left(left);
  n = rotate_right(n);

  if (mid_balance > 0) {
    n->left->balance = 0;
    n->right->balance = -1;
  } else if (mid_balance < 0) {
    n->left->balance = 1;
    n->right->balance = 0;
  } else {
    n->left->balance = 0;
    n->right->balance = 0;
  }
  n->balance = 0;
  return n;
}

static Tnode *rebalance_right_insert(Tnode *n) {
  Tnode *right = n->right;

  if (right->balance <= 0) {
    n = rotate_left(n);
    n->balance = 0;
    n->left->balance = 0;
    return n;
  }

  Tnode *mid = right->left;
  int mid_balance = mid->balance;
  n->right = rotate_right(right);
  n = rotate_left(n);

  if (mid_balance < 0) {
    n->left->balance = 1;
    n->right->balance = 0;
  } else if (mid_balance > 0) {
    n->left->balance = 0;
    n->right->balance = -1;
  } else {
    n->left->balance = 0;
    n->right->balance = 0;
  }
  n->balance = 0;
  return n;
}

static Tnode *rebalance_left_delete(Tnode *n, int *shorter) {
  Tnode *left = n->left;

  if (left->balance >= 0) {
    int left_balance = left->balance;
    n = rotate_right(n);
    if (left_balance == 0) {
      n->balance = -1;
      n->right->balance = 1;
      *shorter = 0;
    } else {
      n->balance = 0;
      n->right->balance = 0;
      *shorter = 1;
    }
    return n;
  }

  Tnode *mid = left->right;
  int mid_balance = mid->balance;
  n->left = rotate_left(left);
  n = rotate_right(n);

  if (mid_balance > 0) {
    n->left->balance = 0;
    n->right->balance = -1;
  } else if (mid_balance < 0) {
    n->left->balance = 1;
    n->right->balance = 0;
  } else {
    n->left->balance = 0;
    n->right->balance = 0;
  }
  n->balance = 0;
  *shorter = 1;
  return n;
}

static Tnode *rebalance_right_delete(Tnode *n, int *shorter) {
  Tnode *right = n->right;

  if (right->balance <= 0) {
    int right_balance = right->balance;
    n = rotate_left(n);
    if (right_balance == 0) {
      n->balance = 1;
      n->left->balance = -1;
      *shorter = 0;
    } else {
      n->balance = 0;
      n->left->balance = 0;
      *shorter = 1;
    }
    return n;
  }

  Tnode *mid = right->left;
  int mid_balance = mid->balance;
  n->right = rotate_right(right);
  n = rotate_left(n);

  if (mid_balance < 0) {
    n->left->balance = 1;
    n->right->balance = 0;
  } else if (mid_balance > 0) {
    n->left->balance = 0;
    n->right->balance = -1;
  } else {
    n->left->balance = 0;
    n->right->balance = 0;
  }
  n->balance = 0;
  *shorter = 1;
  return n;
}

static Tnode *insert(Tnode *root, int key, int *ok, int *taller) {
  if (*ok == 0)
    return root;
  if (root == NULL) {
    Tnode *node = (Tnode *)malloc(sizeof(Tnode));
    if (node == NULL) {
      *ok = 0;
      return NULL;
    }
    node->key = key;
    node->balance = 0;
    node->left = NULL;
    node->right = NULL;
    *taller = 1;
    return node;
  }

  if (key <= root->key) {
    root->left = insert(root->left, key, ok, taller);
    if (*ok == 0 || *taller == 0)
      return root;
    root->balance++;
    if (root->balance == 0)
      *taller = 0;
    else if (root->balance == 1)
      *taller = 1;
    else {
      root = rebalance_left_insert(root);
      *taller = 0;
    }
  } else {
    root->right = insert(root->right, key, ok, taller);
    if (*ok == 0 || *taller == 0)
      return root;
    root->balance--;
    if (root->balance == 0)
      *taller = 0;
    else if (root->balance == -1)
      *taller = 1;
    else {
      root = rebalance_right_insert(root);
      *taller = 0;
    }
  }

  return root;
}

static Tnode *rebalance_after_left_shrink(Tnode *root, int *shorter) {
  root->balance--;
  if (root->balance == -1)
    *shorter = 0;
  else if (root->balance == 0)
    *shorter = 1;
  else
    root = rebalance_right_delete(root, shorter);
  return root;
}

static Tnode *rebalance_after_right_shrink(Tnode *root, int *shorter) {
  root->balance++;
  if (root->balance == 1)
    *shorter = 0;
  else if (root->balance == 0)
    *shorter = 1;
  else
    root = rebalance_left_delete(root, shorter);
  return root;
}

static Tnode *delete_max(Tnode *root, int *key_out, int *shorter) {
  if (root->right == NULL) {
    *key_out = root->key;
    Tnode *tmp = root->left;
    free(root);
    *shorter = 1;
    return tmp;
  }

  root->right = delete_max(root->right, key_out, shorter);
  if (*shorter)
    root = rebalance_after_right_shrink(root, shorter);
  return root;
}

static Tnode *delete_node(Tnode *root, int key, int *shorter) {
  if (root == NULL) {
    *shorter = 0;
    return NULL;
  }

  if (key < root->key) {
    root->left = delete_node(root->left, key, shorter);
    if (*shorter)
      root = rebalance_after_left_shrink(root, shorter);
  } else if (key > root->key) {
    root->right = delete_node(root->right, key, shorter);
    if (*shorter)
      root = rebalance_after_right_shrink(root, shorter);
  } else {
    if (root->left == NULL && root->right == NULL) {
      free(root);
      *shorter = 1;
      return NULL;
    } else if (root->left == NULL) {
      Tnode *tmp = root->right;
      free(root);
      *shorter = 1;
      return tmp;
    } else if (root->right == NULL) {
      Tnode *tmp = root->left;
      free(root);
      *shorter = 1;
      return tmp;
    } else {
      int pred_key;
      root->left = delete_max(root->left, &pred_key, shorter);
      root->key = pred_key;
      if (*shorter)
        root = rebalance_after_left_shrink(root, shorter);
    }
  }

  return root;
}

static void free_tree(Tnode *root) {
  if (root == NULL)
    return;
  free_tree(root->left);
  free_tree(root->right);
  free(root);
}

static void write_tree(Tnode *root, FILE *out) {
  if (root == NULL)
    return;
  int key = root->key;
  unsigned char bits = 0;
  if (root->left != NULL)
    bits |= 2;
  if (root->right != NULL)
    bits |= 1;
  fwrite(&key, sizeof(int), 1, out);
  fwrite(&bits, sizeof(unsigned char), 1, out);
  write_tree(root->left, out);
  write_tree(root->right, out);
}

int build_mode(FILE *fin, FILE *fout) {
  Tnode *root = NULL;
  int key;
  char op;
  int ok = 1;
  size_t key_read;
  size_t op_read;

  while (1) {
    key_read = fread(&key, sizeof(int), 1, fin);
    if (key_read == 0)
      break;
    op_read = fread(&op, sizeof(char), 1, fin);
    if (op_read != 1) {
      ok = 0;
      break;
    }
    if (op == 'i') {
      int taller = 0;
      root = insert(root, key, &ok, &taller);
    }
    else if (op == 'd') {
      int shorter = 0;
      root = delete_node(root, key, &shorter);
    }
    else {
      ok = 0;
      break;
    }
    if (ok == 0)
      break;
  }

  write_tree(root, fout);
  free_tree(root);
  return ok;
}
