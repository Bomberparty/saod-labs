#include "dstack.h"

struct stack* new_dstack()
{
    struct stack* pt = (struct stack*)malloc(sizeof(struct stack));
    pt->top = NULL;
    return pt;
}

int dstack_is_empty(struct stack* pt)
{
    return pt->top == NULL;
}

void dstack_push(struct stack* pt, int elem)
{
    struct stack_node* new_top = (struct stack_node*)malloc(sizeof(struct stack_node));
    if (dstack_is_empty(pt)) {
        pt->top = new_top;
        pt->top->data = elem;
        pt->top->prev = NULL;
        return;
    }
    new_top->data = elem;
    new_top->prev = pt->top;
    pt->top = new_top;
}

int dstack_pop(struct stack* pt)
{
    int top_elem = pt->top->data;
    struct stack_node* new_top = pt->top->prev;
    struct stack_node* old_top = pt->top;
    pt->top = new_top;
    free(old_top);
    return top_elem;
}