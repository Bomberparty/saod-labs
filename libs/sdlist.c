#include "sdlist.h"

struct sdlist* new_sdlist(int len)
{
    struct sdlist* pt = (struct sdlist*)malloc(sizeof(struct sdlist));
    pt->items = (struct sdlist_node*)malloc(sizeof(struct sdlist_node) * (len + 1));
    pt->len = len;
    pt->count = 0;
    pt->items[0].is_free = 0;
    for (int i = 1; i < len + 1; i++)
        pt->items[i].is_free = 1;
    pt->items[0].next_cell = -1;
    return pt;
}

int sdlist_is_empty(struct sdlist* pt)
{
    return pt->items[0].next_cell == -1;
}

int sdlist_is_full(struct sdlist* pt)
{
    return pt->count == pt->len;
}

void sdlist_push(struct sdlist* pt, int data)
{
    int ffree = 0, current = 0;
    for (int i = 1; i < (pt->len + 1); i++) {
        if (pt->items[i].is_free) {
            ffree = i;
            break;
        }
    }
    while (pt->items[current].next_cell != -1)
        current = pt->items[current].next_cell;
    pt->items[current].next_cell = ffree;
    pt->items[ffree].data = data;
    pt->items[ffree].is_free = 0;
    pt->items[ffree].next_cell = -1;
    pt->count++;
}

void sdlist_insert_before(struct sdlist* pt, int data, int target_index)
{
    int ffree = 0, prev_index = 0;
    for (int i = 1; i < (pt->len + 1); i++) {
        if (pt->items[i].is_free) {
            ffree = i;
            break;
        }
    }
    if (target_index == pt->items[0].next_cell) {
        pt->items[ffree].next_cell = pt->items[0].next_cell;
        pt->items[0].next_cell = ffree;
    } else {
        prev_index = pt->items[0].next_cell;
        while (pt->items[prev_index].next_cell != target_index)
            prev_index = pt->items[prev_index].next_cell;
        pt->items[ffree].next_cell = pt->items[prev_index].next_cell;
        pt->items[prev_index].next_cell = ffree;
    }
    pt->items[ffree].data = data;
    pt->items[ffree].is_free = 0;
    pt->count++;
}

void sdlist_insert_after(struct sdlist* pt, int data, int target_index)
{
    int ffree = 0;
    for (int i = 1; i < (pt->len + 1); i++) {
        if (pt->items[i].is_free) {
            ffree = i;
            break;
        }
    }
    pt->items[ffree].next_cell = pt->items[target_index].next_cell;
    pt->items[target_index].next_cell = ffree;
    pt->items[ffree].data = data;
    pt->items[ffree].is_free = 0;
    pt->count++;
}

void sdlist_remove(struct sdlist* pt, int index)
{
    int prev_index = pt->items[0].next_cell,
        next_index = pt->items[index].next_cell;
    while (pt->items[prev_index].next_cell != index)
        prev_index = pt->items[prev_index].next_cell;
    if (next_index == -1)
        pt->items[prev_index].next_cell = -1;
    else
        pt->items[prev_index].next_cell = next_index;
    pt->items[index].is_free = 1;
    pt->count--;
}

int sdlist_find(struct sdlist* pt, int query)
{
    int current = pt->items[0].next_cell;
    while (current != -1) {
        if (pt->items[current].data == query)
            return current;
        current = pt->items[current].next_cell;
    }
    return -1;
}