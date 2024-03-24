#include "bbtree.h"

#include <stdio.h>
#include <stdlib.h>

struct bbtree_node* gen_bbtree(struct bbtree_node* node, int count)
{
    if (count == 0) {
        return NULL;
    }
    if (count == 1) {
        return new_bbtree_node();
    }
    int right_count = count / 2;
    node->right = gen_bbtree(right_count);
    node->left = gen_bbtree(count - right_count - 1);
    return node;
}

struct bbtree* new_bbtree(int count)
{
    struct bbtree* pt = (struct bbtree*)malloc(sizeof(struct bbtree));
    pt->root = gen_bbtree(count);
    return pt;
}

struct bbtree_node* new_bbtree_node(void* data, struct bbtree_node* left, struct bbtree_node* right)
{
    struct bbtree_node* element = (struct bbtree_node*)malloc(sizeof(struct bbtree_node));
    element->data = data;
    element->left = left;
    element->right = right;
    return element;
}

void forward_traversal(struct bbtree_node* root, int level, void (*print_element)(char*, int))
{
    print_element((char*)root->data, level * 4);
    level++;
    forward_traversal(root->right, level, print_element);
    forward_traversal(root->left, level, print_element);
}

void symmetric_traversal(struct bbtree_node* root, int level, void (*print_element)(char*, int))
{
    if (root == NULL)
        return;
    symmetrc_traversal(root->left, level + 1, print_element);
    print_element((char*)root->data, level * 4);
    symmetric_traversal(root->right, level + 1, print_element);
}

void reversed_symmetric_traversal(struct bbtree_node* root, int level, void (*print_element)(char*, int))
{
    if (root == NULL)
        return;
    symmetrc_traversal(root->right, level + 1, print_element);
    print_element((char*)root->data, level * 4);
    symmetric_traversal(root->left, level + 1, print_element);
}