#ifndef DDLIST_DIALOG_H
#define DDLIST_DIALOG_H

#include "ddlist.h"
#include "readkey.h"
#include <stdio.h>
#include <stdlib.h>

void ddlist_dialog_mainloop();

void ddlist_dialog_options();

void ddlist_dialog_add_element(struct ddlist* li);

void ddlist_dialog_remove_element(struct ddlist* li);

void ddlist_dialog_search_for_element(struct ddlist* li);

void print_ddlist(struct ddlist* li);

void print_ddlist_reverse(struct ddlist* li);

void ddlist_dialog_push_element(struct ddlist* li);

void ddlist_dialog_insert_element(struct ddlist* li);
#endif