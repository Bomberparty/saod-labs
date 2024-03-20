#include "ddlist.h"

struct ddlist* new_ddlist(void (*free_data)(void*))
{
    struct ddlist* pt = (struct ddlist*)malloc(sizeof(struct ddlist));
    pt->first = NULL;
    pt->count = 0;
    pt->free_data = free_data;
    return pt;
}

struct ddlist_node* new_ddlist_node(void* data, struct ddlist_node* prev, struct ddlist_node* next)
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
        data->prev = data;
        data->next = data;
        pt->count++;
        return;
    }
    if (pt->count == 1) {
        pt->first->next = data;
        pt->first->prev = data;
        data->prev = pt->first;
        data->next = pt->first;
        pt->count++;
        return;
    }
    struct ddlist_node* last = pt->first->prev;
    last->next = data;
    pt->first->prev = data;
    data->next = pt->first;
    data->prev = last;
    pt->count++;
}

void ddlist_insert(struct ddlist* pt, struct ddlist_node* data, int index)
{
    struct ddlist_node* current = pt->first;
    if (index < 0) {
        for (int i = 0; i > index; i--)
            current = current->prev;
    } else {
        for (int i = 0; i < index; i++)
            current = current->next;
    }
    struct ddlist_node* cprev = current->prev;
    cprev->next = data;
    current->prev = data;
    data->prev = cprev;
    data->next = current;
    if (index == 0)
        pt->first = data;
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
    if (index == 0)
        pt->first = cur_next;
    pt->count--;

    // Free the data using the provided function pointer
    pt->free_data(current->data);

    return current;
}

int ddlist_find(struct ddlist* pt, void* query, int (*compare)(void*, void*))
{
    struct ddlist_node* current = pt->first;
    for (int i = 0; i < pt->count; i++) {
        if (compare(current->data, query) == 0)
            return i;
        else
            current = current->next;
    }
    return -1;
}