#include "sdlist.h"

struct sdlist* new_sdlist(int len)
{
    struct sdlist* pt = (struct sdlist*)malloc(sizeof(struct sdlist));
    pt->items = (struct sdlist_node*)malloc(sizeof(struct sdlist_node) * (len + 1));
    pt->len = len + 1;
    for (int i = 0; i < pt->len; i++)
        pt->items[i].is_free = 1;
    pt->items[0].next_cell = 1;
    pt->count = 0;
    return pt;
}

int sdlist_is_empty(struct sdlist* pt)
{
    for (int i = 1; i < pt->len; i++) {
        if (pt->items[i].is_free == 0) {
            return 0;
        }
    }
    return 1;
}

int sdlist_is_full(struct sdlist* pt)
{
    for (int i = 1; i < pt->len; i++) {
        if (pt->items[i].is_free == 1) {
            return 0;
        }
    }
    return 1;
}

void sdlist_insert(struct sdlist* pt, int data)
{
    int ffree = 0, sfree = 0;
    for (int i = 1; i < pt->len; i++) {
        if (pt->items[i].is_free) {
            ffree = i;
            break;
        }
    }
    pt->items[ffree].data = data;
    pt->items[ffree].is_free = 0;
    for (int i = 1; i < pt->len; i++) {
        if (pt->items[i].is_free) {
            sfree = i;
            break;
        }
    }
    pt->items[ffree].next_cell = sfree;
    pt->count++;
}

int sdlist_remove(struct sdlist* pt, int index)
{
    int rdata = pt->items[index].data;
    pt->items[index].is_free = 1;
    if (index == pt->items[0].next_cell) {
        pt->items[0].next_cell = pt->items[index].next_cell;
    }
    pt->count--;
    return rdata;
}

int sdlist_find(struct sdlist* pt, int query)
{
    for (int i = 0; i < pt->len; i++) {
        if (pt->items[i].is_free == 0)
            if (pt->items[i].data == query)
                return i;
    }
    return -1;
}