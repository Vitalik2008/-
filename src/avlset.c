
#include "avlset.h"
#include <stdlib.h>

typedef struct Node {
    int32_t key;
    int height;
    uint32_t size;
    struct Node *left;
    struct Node *right;
} Node;

struct AvlSet {
    Node *root;
};

static int height(const Node *n) { return n ? n->height : 0; }
static uint32_t size_of(const Node *n) { return n ? n->size : 0; }

static void update(Node *n) {
    int hl = height(n->left), hr = height(n->right);
    n->height = (hl > hr ? hl : hr) + 1;
    n->size = size_of(n->left) + size_of(n->right) + 1;
}

static int balance_factor(const Node *n) {
    return height(n->left) - height(n->right);
}

static Node *new_node(int32_t key) {
    Node *n = malloc(sizeof(Node));
    if (!n)
        return NULL;
    n->key = key;
    n->height = 1;
    n->size = 1;
    n->left = n->right = NULL;
    return n;
}

static Node *rotate_right(Node *y) {
    Node *x = y->left;
    y->left = x->right;
    x->right = y;
    update(y);
    update(x);
    return x;
}

static Node *rotate_left(Node *x) {
    Node *y = x->right;
    x->right = y->left;
    y->left = x;
    update(x);
    update(y);
    return y;
}

static Node *rebalance(Node *n) {
    update(n);
    int bf = balance_factor(n);
    if (bf > 1) {
        if (balance_factor(n->left) < 0)
            n->left = rotate_left(n->left);
        return rotate_right(n);
    }
    if (bf < -1) {
        if (balance_factor(n->right) > 0)
            n->right = rotate_right(n->right);
        return rotate_left(n);
    }
    return n;
}

static Node *insert_node(Node *n, int32_t key) {
    if (!n)
        return new_node(key);
    if (key < n->key)
        n->left = insert_node(n->left, key);
    else if (key > n->key)
        n->right = insert_node(n->right, key);
    else
        return n;
    return rebalance(n);
}

static Node *remove_min(Node *n, Node **min_out) {
    if (!n->left) {
        *min_out = n;
        return n->right;
    }
    n->left = remove_min(n->left, min_out);
    return rebalance(n);
}

static Node *delete_node(Node *n, int32_t key) {
    if (!n)
        return NULL;
    if (key < n->key) {
        n->left = delete_node(n->left, key);
    } else if (key > n->key) {
        n->right = delete_node(n->right, key);
    } else {
        if (!n->left || !n->right) {
            Node *child = n->left ? n->left : n->right;
            free(n);
            return child;
        }
        Node *m;
        Node *new_right = remove_min(n->right, &m);
        m->left = n->left;
        m->right = new_right;
        free(n);
        n = m;
    }
    return rebalance(n);
}

static void free_tree(Node *n) {
    if (!n)
        return;
    free_tree(n->left);
    free_tree(n->right);
    free(n);
}

static uint32_t count_less(const Node *n, int64_t x) {
    uint32_t count = 0;
    while (n) {
        if (n->key < x) {
            count += size_of(n->left) + 1;
            n = n->right;
        } else {
            n = n->left;
        }
    }
    return count;
}

AvlSet *avlset_create(void) {
    return calloc(1, sizeof(AvlSet));
}

void avlset_clear(AvlSet *set) {
    if (!set)
        return;
    free_tree(set->root);
    set->root = NULL;
}

void avlset_destroy(AvlSet *set) {
    if (!set)
        return;
    avlset_clear(set);
    free(set);
}

void avlset_insert(AvlSet *set, int32_t key) {
    set->root = insert_node(set->root, key);
}

void avlset_delete(AvlSet *set, int32_t key) {
    set->root = delete_node(set->root, key);
}

bool avlset_exists(const AvlSet *set, int32_t key) {
    const Node *n = set->root;
    while (n) {
        if (key < n->key)
            n = n->left;
        else if (key > n->key)
            n = n->right;
        else
            return true;
    }
    return false;
}

bool avlset_next(const AvlSet *set, int32_t key, int32_t *result) {
    const Node *n = set->root;
    const Node *best = NULL;
    while (n) {
        if (n->key > key) {
            best = n;
            n = n->left;
        } else {
            n = n->right;
        }
    }
    if (!best)
        return false;
    *result = best->key;
    return true;
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result) {
    const Node *n = set->root;
    const Node *best = NULL;
    while (n) {
        if (n->key < key) {
            best = n;
            n = n->right;
        } else {
            n = n->left;
        }
    }
    if (!best)
        return false;
    *result = best->key;
    return true;
}

bool avlset_kth(const AvlSet *set, uint32_t k, int32_t *result) {
    const Node *n = set->root;
    if (k >= size_of(n))
        return false;
    while (n) {
        uint32_t left = size_of(n->left);
        if (k < left) {
            n = n->left;
        } else if (k == left) {
            *result = n->key;
            return true;
        } else {
            k -= left + 1;
            n = n->right;
        }
    }
    return false;
}

uint32_t avlset_rank(const AvlSet *set, int32_t key) {
    return count_less(set->root, key);
}

uint32_t avlset_range_count(const AvlSet *set, int32_t left, int32_t right) {
    if (left > right)
        return 0;
    return count_less(set->root, (int64_t)right + 1) -
           count_less(set->root, left);
}

int64_t avlset_range_sum(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0;
}

void avlset_delete_range(AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
}
