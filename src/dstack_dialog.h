#ifndef DSTACK_DIALOG_H
#define DSTACK_DIALOG_H

#include "dstack.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

void dstack_dialog_mainloop();

void check_empty(struct stack* st);

void switch_add_el(struct stack* st, struct stack* bin_st);

void generate_n_els(struct stack* st, int min, int max);

void switch_del_el(struct stack* st, struct stack* bin_st);

void print_dstack(struct stack* pt);
#endif