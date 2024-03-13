#include "slist.h"

struct slist* new_slist(int size)
{
    int i;
    struct slist* pt = (struct slist*)malloc(sizeof(struct slist));
    pt->items = (int*)malloc(sizeof(int*) * size);
    pt->size = size;
    pt->len = 0;
    for (i = 0; i < size; i++)
        pt->items[i] = 0;
    return pt;
}

int slist_is_empty(struct slist* pt)
{
    for (int i = 0; i < pt->size; i++) {
        if (pt->items[i] != 0)
            return 0;
    }
    return 1;
}

int slist_is_full(struct slist* pt)
{
    return pt->len == pt->size;
}

void slist_insert(struct slist* pt, int data)
{
    int current = 0;
    while (pt->items[current] < data && current < pt->len)
        current++;
    for (int i = pt->len; i > current; i--)
        pt->items[i] = pt->items[i - 1];
    pt->items[current] = data;
    pt->len++;
}

int slist_remove(struct slist* pt, int index)
{
    int rm_data = pt->items[index];
    for (int i = index; i < pt->size - 1; i++)
        pt->items[i] = pt->items[i + 1];
    pt->len--;
    pt->items[pt->len] = 0;
    return rm_data;
}

int slist_find(struct slist* pt, int value)
{
    int i;
    for (i = 0; i < pt->len; i++) {
        if (pt->items[i] == value)
            return i;
    }
    return -1;
}