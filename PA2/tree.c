#include "tree.h"
#include <string.h>
#include <ctype.h>

static bool node_capacity(TreeInfo *T, int need) {
    if (need <= T->capacity) return true;

    int oldcap = T->capacity;
    int newcap = (oldcap > 0) ? oldcap : 16;
    while (newcap < need) newcap *= 2;

    char *new_type = malloc((size_t)newcap * sizeof(*new_type));
    int  *new_id = malloc((size_t)newcap * sizeof(*new_id));
    int  *new_w = malloc((size_t)newcap * sizeof(*new_w));
    int  *new_h = malloc((size_t)newcap * sizeof(*new_h));
    int  *new_x = malloc((size_t)newcap * sizeof(*new_x));
    int  *new_y = malloc((size_t)newcap * sizeof(*new_y));

    if (!new_type || !new_id || !new_w || !new_h || !new_x || !new_y) {
        free(new_type); free(new_id); free(new_w);
        free(new_h); free(new_x); free(new_y);
        return false;
    }

    for (int i = 0; i < oldcap; i++) {
        new_type[i] = T->type[i];
        new_id[i] = T->block_id[i];
        new_w[i] = T->w[i];
        new_h[i] = T->h[i];
        new_x[i] = T->x[i];
        new_y[i] = T->y[i];
    }

    for (int i = oldcap; i < newcap; i++) {
        new_type[i] = '?';
        new_id[i] = -1;
        new_w[i] = 0;
        new_h[i] = 0;
        new_x[i] = 0;
        new_y[i] = 0;
    }

    free(T->type);
    free(T->block_id);
    free(T->w);
    free(T->h);
    free(T->x);
    free(T->y);

    T->type = new_type;
    T->block_id = new_id;
    T->w = new_w;
    T->h = new_h;
    T->x = new_x;
    T->y = new_y;
    T->capacity = newcap;

    return true;
}

static bool block_capacity(TreeInfo *T, int need) {
    if (need <= T->blocks_cap) return true;

    int oldcap = T->blocks_cap;
    int newcap = (oldcap > 0) ? oldcap : 16;
    while (newcap < need) newcap *= 2;

    int *new_arr = malloc((size_t)newcap * sizeof(*new_arr));
    if (!new_arr) return false;

    for (int i = 0; i < T->nblocks; i++) {
        new_arr[i] = T->blocks_idx[i];
    }

    free(T->blocks_idx);
    T->blocks_idx = new_arr;
    T->blocks_cap = newcap;
    return true;
}

bool treeinfo_init(TreeInfo *T, int init_cap_nodes, int init_cap_blocks) {
    if (!T) return false;
    memset(T, 0, sizeof(*T));

    if (init_cap_nodes < 1) init_cap_nodes = 16;
    if (init_cap_blocks < 1) init_cap_blocks = 16;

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

    if (!node_capacity(T, init_cap_nodes)) return false;
    if (!block_capacity(T, init_cap_blocks)) return false;

    return true;
}

void treeinfo_destroy(TreeInfo *T) {
    if (!T) return;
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

static bool parse_line(const char *s, ParsedLine *out) {
    if (!s || !out) return false;

    size_t len = strlen(s);
    while (len > 0 && (s[len-1] == '\n' || s[len-1] == '\r' || s[len-1] == ' ' || s[len-1] == '\t')) len--;

    if (len == 0) return false;

    if (len == 1 && (s[0] == 'H' || s[0] == 'V')) {
        out->type = s[0];
        out->id = -1;
        out->w = out->h = 0;
        return true;
    }

    int id=0, w=0, h=0;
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
    if (!fp) return false;

    char buf[256];
    while (fgets(buf, sizeof(buf), fp)) {
        // skip empty lines
        size_t len = strlen(buf);
        while (len > 0 && (buf[len-1] == '\n' || buf[len-1] == '\r' || buf[len-1] == ' ' || buf[len-1] == '\t')) len--;
        if (len == 0) continue;
        
        return parse_line(buf, pl);
    }
    return false;
}

static TreeNode* new_node(TreeInfo *T) {
    if (!T) return NULL;
    int idx = T->node_count;

    if (!node_capacity(T, idx + 1)) return NULL;

    TreeNode *node = (TreeNode*)malloc(sizeof(TreeNode));
    if (!node) return NULL;

    node->idx = idx;
    node->left = NULL;
    node->right = NULL;

    // default attributes
    T->type[idx] = '?';
    T->block_id[idx] = -1;
    T->w[idx] = 0;
    T->h[idx] = 0;
    T->x[idx] = 0;
    T->y[idx] = 0;

    T->node_count++;
    return node;
}

static TreeNode* build_rec(FILE *fp, TreeInfo *T) {
    ParsedLine pl;
    if (!read_next_parsed(fp, &pl)) return NULL;

    TreeNode *node = new_node(T);
    if (!node) return NULL;

    int idx = node->idx;

    if (pl.type == 'H' || pl.type == 'V') {
        T->type[idx] = pl.type;
        node->left  = build_rec(fp, T);
        node->right = build_rec(fp, T);

        if (!node->left || !node->right) {
            free_tree(node);
            return NULL;
        }
        return node;
    }

    if (pl.type == 'B') {
        T->type[idx] = 'B';
        T->block_id[idx] = pl.id;
        T->w[idx] = pl.w;
        T->h[idx] = pl.h;

        if (!block_capacity(T, T->nblocks + 1)) {
            free(node);
            return NULL;
        }
        T->blocks_idx[T->nblocks++] = idx;
        return node;
    }
    free(node);
    return NULL;
}

TreeNode* build_tree_preorder(FILE *fp, TreeInfo *T) {
    if (!fp || !T) return NULL;
    return build_rec(fp, T);
}

void free_tree(TreeNode *root) {
    if (!root) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}
