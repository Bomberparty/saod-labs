#ifndef SLIST_DIALOG_H
#define SLIST_DIALOG_H

#include "slist.h"
#include <math.h>
#include <time.h>

void read_key();

void print_options();

void print_list(struct slist* li);

void search_for_element(struct slist* li);

void add_element(struct slist* li);

void delete_element(struct slist* li);

void slist_dialog_mainloop();
#endif