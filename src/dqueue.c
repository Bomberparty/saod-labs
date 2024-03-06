#include "dqueue.h"

struct dqueue* new_dqueue()
{
    struct dqueue* pt = (struct dqueue*)malloc(sizeof(struct dqueue));
    pt->first = NULL;
    pt->last = NULL;
    return pt;
}

int dqueue_is_empty(struct dqueue* pt)
{
    return pt->first == NULL;
}

void dqueue_push(struct dqueue* pt, struct dqueue_node* data)
{
    struct dqueue_node* last_elem;
    if (dqueue_is_empty(pt)) {
        pt->first = data;
        pt->last = data;
        return;
    }
    last_elem = pt->last;
    last_elem->next = data;
    pt->last = data;
}

char dqueue_pop(struct dqueue* pt)
{
    struct dqueue_node* old_first = pt->first;
    char data = pt->first->data;
    pt->first = pt->first->next;
    free(old_first);
    return data;
}