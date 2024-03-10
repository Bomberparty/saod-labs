#ifndef SLIST_DIALOG_H
#define SLIST_DIALOG_H

#include "readkey.h"
#include "slist.h"
#include <math.h>
#include <time.h>

void slist_dialog_print_options();

void print_slist(struct slist* li);

void slist_dialog_search_for_element(struct slist* li);

void slist_dialog_add_element(struct slist* li);

void delete_element(struct slist* li);

void slist_dialog_mainloop();
#endif