#ifndef DLIST_DIALOG_H
#define DLIST_DIALOG_H

#include "dlist.h"
#include <stdio.h>

void dlist_dialog_mainloop();

void dialog_options();

void read_key();

void add_element(struct dlist* li, struct dlist* bin_li);

void remove_element(struct dlist* li, struct dlist* bin_li);

void search_for_element(struct dlist* li);

void print_dlist(struct dlist* li);

void push_element_from(struct dlist* li, struct dlist* bin_li);

void insert_element_from(struct dlist* li, struct dlist* bin_li);

void push_element(struct dlist* li);

void insert_element(struct dlist* li);
#endif