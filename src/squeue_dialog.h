#ifndef SQUEUE_DIALOG_H
#define SQUEUE_DIALOG_H

#include "squeue.h"
#include <stdio.h>

void squeue_dialog_mainloop();

void check_empty(struct squeue* qu);

void check_filled(struct squeue* qu);

void add_element_to_the_end(struct squeue* qu);

void delete_element_from_the_beginning(struct squeue* qu);

void print_squeue(struct squeue* qu);
#endif