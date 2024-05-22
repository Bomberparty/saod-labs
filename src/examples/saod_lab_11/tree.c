#include "tree.h"
#include "tree_stack.h"
#include "typedefs.h"
#include "utils.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
void tree_node_print(struct tree_node* node, u64 level)
{
    for (u64 i = 0; i < level; i++)
        printf("\t");
    printf("%d\n", node->data);
}
struct tree_node* tree_node_create_random()
{
    struct tree_node* node;
    node = (struct tree_node*)malloc(sizeof(struct tree_node));
    node->data = randnum(0, 99);
    node->left = NULL;
    node->right = NULL;
    return node;
}
struct tree_node* tree_node_create(int data)
{
    struct tree_node* node;
    node = (struct tree_node*)malloc(sizeof(struct tree_node));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}
void tree_add_random_node(struct tree_node* node, u64 count)
{
    if (count / 2 + count % 2 > 0) {
        node->right = tree_node_create_random();
        tree_add_random_node(node->right, count / 2 + count % 2 - 1);
    }
    if (count / 2 > 0) {
        node->left = tree_node_create_random();
        tree_add_random_node(node->left, count / 2 - 1);
    }
}
bool tree_add_node(struct tree_node* node, bool is_left, int data)
{
    if (is_left && node->left != NULL | !is_left && node->right != NULL)
        return true;
    if (is_left)
        node->left = tree_node_create(data);
    else
        node->right = tree_node_create(data);
    return false;
}
struct tree_node* tree_avl_create(u64 len)
{
    struct tree_node* root;
    root = tree_node_create_random();
    tree_add_random_node(root, len - 1);
    return root;
}
void tree_remove(struct tree_node* node)
{
    if (node == NULL)
        return;
    tree_remove(node->left);
    tree_remove(node->right);
    free(node);
}
void tree_iter_direct_order(struct tree_node* node, u64 level)
{
    if (node == NULL)
        return;
    tree_node_print(node, level);
    tree_iter_direct_order(node->left, level + 1);
    tree_iter_direct_order(node->right, level + 1);
}
void tree_iter_sym_order(struct tree_node* node, u64 level)
{
    if (node == NULL)
        return;
    tree_iter_sym_order(node->left, level + 1);
    tree_node_print(node, level);
    tree_iter_sym_order(node->right, level + 1);
}
void tree_iter_rev_sym_order(struct tree_node* node, u64 level)
{
    if (node == NULL)
        return;
    tree_iter_rev_sym_order(node->right, level + 1);
    tree_node_print(node, level);
    tree_iter_rev_sym_order(node->left, level + 1);
}
void tree_unrecursive_iter_sym_order(struct tree_node* root)
{
    struct tree_node* cur_node;
    struct tree_stack* st;
    int cur_lvl;
    if (root == NULL)
        return;
    st = tree_stack_create();
    cur_node = root;
    cur_lvl = 0;
    while (true) {
        while (cur_node != NULL) {
            tree_stack_push(st, cur_lvl, (void*)cur_node);
            cur_lvl++;
            cur_node = cur_node->left;
        }
        if (tree_stack_is_empty(st))
            break;
        tree_stack_pop(st, &cur_lvl, (void**)&cur_node);
        tree_node_print(cur_node, cur_lvl);
        cur_node = cur_node->right;
        cur_lvl++;
    }
    tree_stack_remove(st);
}
bool tree_find(struct tree_node* node, int data, struct tree_node** res)
{
    if (node == NULL)
        return false;

    if (node->data == data) {
        *res = node;
        return true;
    }
    return tree_find(node->left, data, res) || tree_find(node->right, data, res);
}