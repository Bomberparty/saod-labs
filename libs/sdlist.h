#ifndef SDLIST_H
#define SDLIST_H

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct sdlist_node {
    int data;
    int is_free;
    int next_cell;
};

struct sdlist {
    struct sdlist_node* items;
    int len;
    int count;
};

struct sdlist* new_sdlist(int len);

int sdlist_is_empty(struct sdlist* pt);

int sdlist_is_full(struct sdlist* pt);

void sdlist_push(struct sdlist* pt, int data);

void sdlist_insert_before(struct sdlist* pt, int data, int target_index);

void sdlist_insert_after(struct sdlist* pt, int data, int target_index);

void sdlist_remove(struct sdlist* pt, int index);

int sdlist_find(struct sdlist* pt, int query);
#endif