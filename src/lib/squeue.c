#include "squeue.h"

struct squeue* new_squeue(int size)
{
    struct squeue* pt = (struct squeue*)malloc(sizeof(struct squeue));
    pt->first = 0;
    pt->last = 0;
    pt->len = 0;
    pt->items_size = size;
    pt->items = (int*)malloc(sizeof(int) * size);
    return pt;
}

int squeue_is_empty(struct squeue* pt)
{
    return pt->len == 0;
}

int squeue_is_full(struct squeue* pt)
{
    return pt->items_size == pt->len;
}

void squeue_push(struct squeue* pt, int data)
{
    if (squeue_is_full(pt))
        return;
    pt->items[pt->last++] = data;
    pt->len++;
    if (pt->last == pt->items_size)
        pt->last = 0;
}

int squeue_pop(struct squeue* pt)
{
    if (squeue_is_empty(pt))
        return -1;
    int data = pt->items[pt->first];
    if (++pt->first == pt->items_size)
        pt->first = 0;
    pt->len--;
    return data;
}