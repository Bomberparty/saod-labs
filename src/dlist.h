#ifndef DLIST_H
#define DLIST_H

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct dlist_node {
    int data;
    struct dlsit_node* next;
};

struct dlist {
    struct dlist_node* first;
    struct dlist_node* last;
    int count;
};

struct dlist* new_dlist();

int dlist_is_empty(struct dlist* pt);

void dlist_push(struct dlist* pt, struct dlist_node* data);

void dlist_insert(struct dlist* pt, struct dlist_node* data, int index);

int dlist_remove(struct dlist* pt, int index);

int dlist_find(struct dlist* pt, int query);
#endif