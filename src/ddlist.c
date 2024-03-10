#include "ddlist.h"

struct ddlist* new_ddlist()
{
    struct ddlist* pt = (struct ddlist*)malloc(sizeof(struct ddlist));
    pt->first = NULL;
    pt->last = NULL;
    pt->count = 0;
    return pt;
}

struct ddlist_node* new_ddlist_node(int data, struct ddlist_node* prev, struct ddlist_node* next)
{
    struct ddlist_node* nd = (struct ddlist_node*)malloc(sizeof(struct ddlist_node));
    nd->data = data;
    nd->prev = prev;
    nd->next = next;
    return nd;
}

int ddlist_is_empty(struct ddlist* pt)
{
    return pt->count == 0;
}

void ddlist_push(struct ddlist* pt, struct ddlist_node* data)
{
    if (ddlist_is_empty(pt)) {
        pt->first = data;
        pt->last = data;
        pt->count++;
        return;
    }
    pt->last->next = data;
    pt->last = data;
    pt->count++;
    return;
}