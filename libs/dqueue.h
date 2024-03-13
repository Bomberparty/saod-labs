#ifndef DQUEUE_H
#define DQUEUE_H

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct dqueue_node {
    char data;
    struct dqueue_node* next;
};

struct dqueue {
    struct dqueue_node* first;
    struct dqueue_node* last;
};

struct dqueue* new_dqueue();

int dqueue_is_empty(struct dqueue* pt);

void dqueue_push(struct dqueue* pt, struct dqueue_node* data);

char dqueue_pop(struct dqueue* pt);
#endif