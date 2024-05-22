#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct btree btree_t;
typedef struct btree_node btree_node_t;

struct btree_node {
    bool is_leaf; /* Is particular node a leaf */
    int* keys; /* Keys array */
    int num_keys; /* The keys' array size */
    btree_node_t* parent; /* A link to parent */
    btree_node_t** children; /* Size have to remain under keys_size + 1 */
    int num_children; /* The number of children */
};

struct btree {
    btree_node_t* root; /* The root of the tree */
    int order; /* Determines the max keys_size */
};

/* New b-tree */
btree_t* new_btree(int order);

/* New b-tree node with all nulls */
btree_node_t* new_btree_node_null(btree_t* self);

/* New b-tree node with some nulls / without nulls at all

notice: self and is_leaf should be initialtized */
btree_node_t*
new_btree_node(btree_t* self,
    bool is_leaf,
    int* keys,
    int num_keys,
    btree_node_t* parent,
    btree_node_t** children,
    int num_children);

/* Search in b-tree

NULL to current, if starting a search */
btree_node_t*
btree_search(btree_t* self, btree_node_t* current, int query);

/* Insertion into b-tree */
void btree_insert(btree_t* self, int key);

void __btree_insert_nonfull(btree_t* self,
    btree_node_t* target,
    btree_node_t* l_child,
    btree_node_t* r_child,
    int key);

void __btree_delete_target(btree_t* self, btree_node_t* target);

void __btree_split_node(btree_t* self,
    btree_node_t* target,
    btree_node_t* l_child,
    btree_node_t* r_child,
    int key);

/* A b-tree output with `<stdio.h>`

`current = self->root` and `level = 0` to initialize */
void btree_print(btree_t* self, btree_node_t* current, int level);

int main();