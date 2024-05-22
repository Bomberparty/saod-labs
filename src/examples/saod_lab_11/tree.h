#ifndef TREE_H
#define TREE_H
#include "typedefs.h"
#include <stdbool.h>
struct tree_node {
    int data;
    struct tree_node* left;
    struct tree_node* right;
};
struct tree_node* tree_avl_create(u64);
struct tree_node* tree_node_create(int data);
bool tree_add_node(struct tree_node* node, bool left, int data);
void tree_remove(struct tree_node*);
void tree_iter_direct_order(struct tree_node*, u64);
void tree_iter_sym_order(struct tree_node*, u64);
void tree_iter_rev_sym_order(struct tree_node*, u64);
void tree_unrecursive_iter_sym_order(struct tree_node*);
bool tree_find(struct tree_node*, int, struct tree_node**);
#endif