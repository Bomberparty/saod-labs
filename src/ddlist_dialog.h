#ifndef DDLIST_DIALOG_H
#define DDLIST_DIALOG_H

#include "ddlist.h"
#include <stdio.h>

void ddlist_dialog_mainloop();

void dialog_options();

void read_key();

void add_element(struct ddlist* li);

void remove_element(struct ddlist* li);

void search_for_element(struct ddlist* li);

void print_ddlist(struct ddlist* li);

void print_ddlist_reverse(struct ddlist* li);

void push_element(struct ddlist* li);

void insert_element(struct ddlist* li);
#endif