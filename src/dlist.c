#include "dlist.h"

struct dlist* new_dlist()
{
    struct dlist* pt = (struct dlist*)malloc(sizeof(struct dlist));
    pt->first = NULL;
    pt->last = NULL;
    return pt;
}

int dlist_is_empty(struct dlist* pt)
{
    return pt->first == NULL;
}

void dlist_push(struct dlist* pt, struct dlist_node* data)
{
    if (dlist_is_empty(pt)) {
        pt->first = data;
        pt->last = data;
        return;
    }
    struct dlist_node* cur_last = pt->last;
    cur_last->next = data;
    pt->last = data;
}