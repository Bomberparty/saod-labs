#ifndef SDLIST_DIALOG_H
#define SDLIST_DIALOG_H

#include "sdlist.h"
#include <stdio.h>

void sdlist_dialog_mainloop();

void dialog_options();

void read_key();

void add_element(struct sdlist* li);

void remove_element(struct sdlist* li);

void search_for_element(struct sdlist* li);

void print_sdlist(struct sdlist* li);
#endif