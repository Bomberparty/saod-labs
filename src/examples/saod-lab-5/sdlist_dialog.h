#ifndef SDLIST_DIALOG_H
#define SDLIST_DIALOG_H

#include "readkey.h"
#include "sdlist.h"
#include <stdio.h>
#include <stdlib.h>

void sdlist_dialog_mainloop();

void sdlist_dialog_options();

void sdlist_dialog_add_element(struct sdlist* li);

void sdlist_dialog_remove_element(struct sdlist* li);

void sdlist_dialog_search_for_element(struct sdlist* li);

void print_sdlist(struct sdlist* li);

void switch_dialog_insert(struct sdlist* li, int val);
#endif