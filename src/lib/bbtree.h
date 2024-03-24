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

void forward_traversal(struct bbtree_node* root, int level, void (*print_element)(char*, int));

void symmetric_traversal(struct bbtree_node* root, int level, void (*print_element)(char*, int));

void reversed_symmetric_traversal(struct bbtree_node* root, int level, void (*print_element)(char*, int));
#endif