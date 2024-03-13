#ifndef DSTACK_H
#define DSTACK_H

#include <stddef.h>
#include <stdlib.h>

struct stack_node {
    int data;
    struct stack_node* prev;
};

struct stack {
    struct stack_node* top;
};

struct stack* new_dstack();

int dstack_is_empty(struct stack* pt);

void dstack_push(struct stack* pt, int elem);

int dstack_pop(struct stack* pt);
#endif