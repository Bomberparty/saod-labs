#include "saod_lab_3.h"
#include "saod_lab_3_defs.h"

#include "dqueue.h"
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void lab_3_dialog_mainloop()
{
    struct dqueue* qu = new_dqueue();
    int cur_time, n_rand, del_add;
    char end_ch;
    srand(time(NULL));
    printf("\033[2J\033[H");
    for (;;) {
        cur_time = (int)time(NULL);
        del_add = my_rand(0, 100) % 2;
        switch (del_add) {
        case 0:
            n_rand = my_rand(1, MAX_ADD_ELEM);
            dqueue_dialog_add_n_random_els(qu, n_rand);
            break;
        case 1:
            n_rand = my_rand(1, MAX_DEL_ELEM);
            dqueue_dialog_del_n_random_els(qu, n_rand);
            break;
        }
        if (!(dqueue_is_empty(qu)))
            dqueue_dialog_print_queue(qu);
        puts("Если желаете остановить программу, введите q.");
        puts("Для продолжения работы программы введите любую другую букву.");
        scanf(" %c", &end_ch);
        if (end_ch == 'q') {
            return;
        } else {
            for (;;) {
                if (cur_time + 5 > time(NULL))
                    continue;
                else
                    break;
            }
        }
    }
}

int my_rand(int min, int max)
{
    return rand() % (max - min + 1) + min;
}

void dqueue_dialog_add_n_random_els(struct dqueue* qu, int n)
{
    int i;
    char rnd_ch;
    puts("Выбрана операция добавления.");
    for (i = 0; i < n; i++) {
        rnd_ch = (char)my_rand(65, 90);
        struct dqueue_node* elem = (struct dqueue_node*)malloc(sizeof(struct dqueue_node));
        if (elem != NULL) {
            elem->data = rnd_ch;
            elem->next = NULL;
            dqueue_push(qu, elem);
        } else {
            if (i != 0)
                printf("Добавлено %d элементов.\n", i);
            else
                puts("Произошла ошибка. Не добавлено ни одного элемента.");
            return;
        }
    }
    printf("Добавлено %d элементов.\n", n);
}

void dqueue_dialog_del_n_random_els(struct dqueue* qu, int n)
{
    int i;
    puts("Выбрана операция удаления.");
    for (i = 0; i < n; i++) {
        if (dqueue_is_empty(qu)) {
            if (i != 0)
                printf("Удалено %d элементов.\n", i);
            else
                puts("Очередь пуста! Удалять нечего!");
            return;
        }
        dqueue_pop(qu);
    }
    printf("Удалено %d элементов.\n", n);
}

void dqueue_dialog_print_queue(struct dqueue* qu)
{
    struct dqueue_node *cur_elem, *next_elem;
    printf("Текущее состояние очереди: ");
    cur_elem = qu->first;
    do {
        printf("%c ", cur_elem->data);
        next_elem = cur_elem->next;
        cur_elem = next_elem;
    } while (next_elem != NULL);
    puts("");
}