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
    struct ddlist_node* last = pt->last;
    last->next = data;
    data->prev = last;
    pt->last = data;
    pt->count++;
    return;
}

void ddlist_insert(struct ddlist* pt, struct ddlist_node* data, int index)
{
    struct ddlist_node* current = pt->first;
    if (index == 0) {
        pt->first = data;
        data->next = current;
        data->prev = NULL;
        pt->count++;
        return;
    }
    if (index == pt->count - 1) {
        current = pt->last;
        data->prev = current;
        pt->last = data;
        data->next == NULL;
        pt->count++;
        return;
    }
    for (int i = 0; i < index; i++)
        current = current->next;
    struct ddlist_node* cur_prev = current->prev;
    current->prev = data;
    cur_prev->next = data;
    data->prev = cur_prev;
    data->next = current;
    pt->count++;
}

struct ddlist_node* ddlist_remove(struct ddlist* pt, int index)
{
    struct ddlist_node* current = pt->first;
    for (int i = 0; i < index; i++)
        current = current->next;
    struct ddlist_node* cur_prev = current->prev;
    struct ddlist_node* cur_next = current->next;
    cur_prev->next = cur_next;
    cur_next->prev = cur_prev;
    pt->count--;
    return current;
}

int ddlist_find(struct ddlist* pt, int query)
{
    struct ddlist_node* current = pt->first;
    for (int i = 0; i < pt->count; i++) {
        if (current->data == query)
            return i;
        else
            current = current->next;
    }
    return -1;
}