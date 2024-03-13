#ifndef DSTACK_DIALOG_H
#define DSTACK_DIALOG_H

#include "dstack.h"
#include "readkey.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void dstack_dialog_mainloop();

void dstack_dialog_check_empty(struct stack* st);

void dstack_dialog_switch_add_el(struct stack* st, struct stack* bin_st);

void dstack_dialog_generate_n_els(struct stack* st, int min, int max);

void dstack_dialog_switch_del_el(struct stack* st, struct stack* bin_st);

void print_dstack(struct stack* pt);
#endif