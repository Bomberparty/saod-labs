#ifndef SLIST_H
#define SLIST_H

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct slist {
    int* items;
    int size;
    int len;
};

struct slist* new_slist(int size);

int slist_is_empty(struct slist* pt);

int slist_is_full(struct slist* pt);

void slist_insert(struct slist* pt, int data);

int slist_remove(struct slist* pt, int index);

int slist_find(struct slist* pt, int value);
#endif
