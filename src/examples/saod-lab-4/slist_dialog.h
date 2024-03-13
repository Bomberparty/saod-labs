#ifndef SLIST_DIALOG_H
#define SLIST_DIALOG_H

#include "readkey.h"
#include "slist.h"
#include <stdio.h>
#include <stdlib.h>

void slist_dialog_options();

void print_slist(struct slist* li);

void slist_dialog_search_element(struct slist* li);

void slist_dialog_add_element(struct slist* li);

void slist_dialog_remove_element(struct slist* li);

void slist_dialog_mainloop();
#endif