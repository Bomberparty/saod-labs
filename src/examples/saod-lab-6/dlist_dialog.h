#ifndef DLIST_DIALOG_H
#define DLIST_DIALOG_H

#include "dlist.h"
#include "readkey.h"
#include <stdio.h>
#include <stdlib.h>

void dlist_dialog_mainloop();

void dlist_dialog_options();

void dlist_dialog_add_element(struct dlist* li, struct dlist* bin_li);

void dlist_dialog_remove_element(struct dlist* li, struct dlist* bin_li);

void dlist_dialog_search_for_element(struct dlist* li);

void print_dlist(struct dlist* li);

void dlist_dialog_push_element_to(struct dlist* li, struct dlist* bin_li);

void dlist_dialog_insert_element_to(struct dlist* li, struct dlist* bin_li);

void dlist_dialog_push_element(struct dlist* li);

void dlist_dialog_insert_element(struct dlist* li);
#endif