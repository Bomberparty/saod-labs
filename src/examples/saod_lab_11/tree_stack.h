#ifndef TREE_STACK_H
#define TREE_STACK_H
#include <stdbool.h>
struct tree_stack_item {
    int level;
    void* node;
    struct tree_stack_item* next;
};
struct tree_stack {
    struct tree_stack_item* top;
};
struct tree_stack* tree_stack_create();
void tree_stack_remove(struct tree_stack*);
bool tree_stack_push(struct tree_stack* st, int, void*);
bool tree_stack_push_(struct tree_stack* st, struct tree_stack_item* item);
bool tree_stack_pop(struct tree_stack* st, int*, void**);
bool tree_stack_pop_(struct tree_stack* st, struct tree_stack_item** res);
bool tree_stack_is_empty(struct tree_stack* st);
#endif