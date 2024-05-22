#include "tree_stack.h"
#include <stddef.h>
#include <stdlib.h>

struct tree_stack* tree_stack_create()
{
    struct tree_stack* st;

    st = (struct tree_stack*)malloc(sizeof(struct tree_stack));
    st->top = NULL;
    return st;
}

void tree_stack_remove(struct tree_stack* st)
{
    struct tree_stack_item* current;
    struct tree_stack_item* next;

    if (st->top == NULL)
        return;

    current = st->top;
    while (current->next != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    free(current);
    free(st);
}

bool tree_stack_push_(struct tree_stack* st, struct tree_stack_item* item)
{
    item->next = st->top;
    st->top = item;
    return false;
}
#include <stdio.h>
bool tree_stack_push(struct tree_stack* st, int level, void* node)
{
    struct tree_stack_item* item;
    item = (struct tree_stack_item*)malloc(sizeof(struct tree_stack_item));
    item->level = level;
    item->node = node;
    tree_stack_push_(st, item);
    return false;
}

bool tree_stack_pop_(struct tree_stack* st, struct tree_stack_item** res)
{
    if (st->top == NULL)
        return true;
    *res = st->top;
    st->top = st->top->next;
    return false;
}

bool tree_stack_pop(struct tree_stack* st, int* level, void** node)
{
    struct tree_stack_item* current;

    if (tree_stack_pop_(st, &current))
        return true;
    *level = current->level;
    *node = current->node;

    free(current);
    return false;
}

bool tree_stack_is_empty(struct tree_stack* st)
{
    return st->top == NULL;
}
