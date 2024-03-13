#ifndef SQUEUE_DIALOG_H
#define SQUEUE_DIALOG_H

#include "readkey.h"
#include "squeue.h"
#include <stdio.h>

void squeue_dialog_mainloop();

void squeue_dialog_check_empty(struct squeue* qu);

void squeue_dialog_check_filled(struct squeue* qu);

void squeue_dialog_add_element_to_the_end(struct squeue* qu);

void squeue_dialog_delete_element_from_the_beginning(struct squeue* qu);

void print_squeue(struct squeue* qu);
#endif