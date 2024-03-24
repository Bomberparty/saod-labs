#ifndef BBTREE_H
#define BBTREE_H

struct bbtree_node {
    struct bbtree_node* left;
    struct bbtree_node* right;
    void* data;
};

struct bbtree {
    struct bbtree_node* root;
    int count;
};

struct bbtree* new_bbtree(int count);

struct bbtree_node* new_bbtree_node(void* data, struct bbtree_node* left, struct bbtree_node* right);
#endif