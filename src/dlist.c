#include "dlist.h"

struct dlist* new_dlist()
{
    struct dlist* pt = (struct dlist*)malloc(sizeof(struct dlist));
    pt->first = NULL;
    pt->last = NULL;
    pt->count = 0;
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
        pt->count++;
        return;
    }
    pt->last->next = data;
    pt->last = data;
    pt->count++;
}

void dlist_insert(struct dlist* pt, struct dlist_node* data, int index)
{
    struct dlist_node* current = pt->first;
    if (index == 0) {
        pt->first = data;
        data->next = current;
        return;
    }
    for (int i = 0; i < index - 1; i++)
        current = current->next;
    struct dlist_node* cur_next = current->next;
    current->next = data;
    data->next = cur_next;
}

int dlist_remove(struct dlist* pt, int index)
{
    struct dlist_node* current = pt->first;
    int rdata;
    if (index == 0) {
        pt->first = current->next;
        free(current);
        pt->count--;
        return rdata;
    }
    for (int i = 0; i < index - 1; i++)
        current = current->next;
    struct dlist_node* cur_next = current->next;
    rdata = cur_next->data;
    if (cur_next == pt->last)
        pt->last = current;
    current->next = cur_next->next;
    free(cur_next);
    pt->count--;
    return rdata;
}

int dlist_find(struct dlist* pt, int query)
{
    struct dlist_node* current = pt->first;
    int index = 0;
    while (current->data != query) {
        current = current->next;
        index++;
    }
    return index;
}
