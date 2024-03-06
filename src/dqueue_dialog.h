#ifndef DQUEUE_DIALOG_H
#define DQUEUE_DIALOG_H

#include "dqueue.h"
#include "dqueue_defs.h"
#include <math.h>
#include <time.h>

void dqueue_dialog_mainloop();

int my_rand(int min, int max);

void add_n_random_els(struct dqueue* qu, int n);

void del_n_random_els(struct dqueue* qu, int n);

void print_queue(struct dqueue* qu);
#endif