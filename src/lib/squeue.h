#ifndef SQUEUE_H
#define SQUEUE_H

#include <stddef.h>
#include <stdlib.h>

struct squeue {
    int len;
    int* items;
    int items_size;
    int first;
    int last;
};

struct squeue* new_squeue(int size);

int squeue_is_empty(struct squeue* pt);

int squeue_is_full(struct squeue* pt);

void squeue_push(struct squeue* pt, int data);

int squeue_pop(struct squeue* pt);
#endif