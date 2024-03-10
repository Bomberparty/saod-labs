#ifndef DDLIST_H
#define DDLIST_H

#include <stddef.h>
#include <stdlib.h>

struct ddlist_node {
    int data;
    struct ddlist_node* prev;
    struct ddlist_node* next;
};

struct ddlist {
    struct ddlist_node* first;
    struct ddlist_node* last;
    int count;
};

struct ddlist* new_ddlist();

struct ddlist_node* new_ddlist_node(int data, struct ddlist_node* prev, struct ddlist_node* next);

int ddlist_is_empty(struct ddlist* pt);

void ddlist_push(struct ddlist* pt, struct ddlist_node* data);

void ddlist_insert(struct ddlist* pt, struct ddlist_node* data, int index);

struct ddlist_node* ddlist_remove(struct ddlist* pt, int index);

int ddlist_find(struct ddlist* pt, int query);

#endif