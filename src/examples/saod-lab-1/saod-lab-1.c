#include "dstack_dialog.h"

#include "dstack.h"
#include "readkey.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void dstack_dialog_mainloop()
{
    struct stack* st = new_dstack();
    struct stack* bin_st = new_dstack();
    int ans;
    char end;
    printf("\033[2J\033[H");
    for (;;) {
        puts("Что нужно сделать со стеком: ");
        puts("\t1. Проверка пустоты");
        puts("\t2. Добавление элемента на вершину стека");
        puts("\t3. Добавление n случайно сгенерированных значений");
        puts("\t4. Удаление элемента с вершины стека");
        puts("\t5. Вывод текущего состояния стека на экран");
        puts("\t6. Вывод содержимого вспомогательного стека");
        printf("Выберите предпочитаемую вами опцию: ");
        scanf("%d", &ans);
        switch (ans) {
        case 1:
            dstack_dialog_check_empty(st);
            break;

        case 2:
            dstack_dialog_switch_add_el(st, bin_st);
            break;

        case 3:
            dstack_dialog_generate_n_els(st, 10, 1000);
            break;

        case 4:
            dstack_dialog_switch_del_el(st, bin_st);
            break;
        case 5:
            print_dstack(st);
            break;

        case 6:
            print_dstack(bin_st);

            break;

        default:
            printf("\033[2J\033[H");
            puts("Выбрана неверная опция!");
            read_key();
            break;
        }
        printf("\033[2J\033[H");
    }
}

void dstack_dialog_check_empty(struct stack* st)
{
    printf("\033[2J\033[H");
    if (dstack_is_empty(st))
        puts("Стек пуст!");
    else
        puts("В стеке есть элементы!");
    read_key();
}

void dstack_dialog_switch_add_el(struct stack* st, struct stack* bin_st)
{
    int ans, val, temp;
    printf("\033[2J\033[H");
    if (!(dstack_is_empty(bin_st))) {
        puts("1. Добавить элемент из вспомогательного стека");
        puts("2. Добавить новый элемент на вершину стека");
        printf("Выберите предпочитаемую вами опцию: ");
        scanf("%ld", &ans);
        struct stack_node* top;
        struct stack_node* bin_top;
        switch (ans) {
        case 1:
            top = st->top;
            bin_top = bin_st->top;
            bin_st->top = bin_top->prev;
            st->top = bin_top;
            bin_top->prev = top;
            break;
        case 2:
            printf("Введите число которое хотите добавить в стек: ");
            scanf("%d", &val);
            dstack_push(st, val);
            break;
        default:
            puts("Выбрана неверная опция!");
            break;
        }
        return;
    }
    printf("Введите число которое хотите добавить в стек: ");
    {
        int ans;
        scanf("%d", &ans);
        dstack_push(st, ans);
    }
    return;
}

void dstack_dialog_generate_n_els(struct stack* st, int min, int max)
{
    srand(time(0));
    int ans;
    printf("\033[2J\033[H");
    printf("Введите количество элементов, которые хотите сгенерировать: ");
    scanf("%d", &ans);
    for (int i = 0; i < ans; ++i) {
        int* rnd = (int*)malloc(sizeof(int));
        *rnd = rand() % (max - min + 1) + min;
        dstack_push(st, *rnd);
        free(rnd);
    }
}

void dstack_dialog_switch_del_el(struct stack* st, struct stack* bin_st)
{
    int ans;
    printf("\033[2J\033[H");
    if (!(dstack_is_empty(st))) {
        puts("1. Удалить элемент из стека навсегда");
        puts("2. Переместить во вспомогательный стек");
        printf("Выберите предпочитаемую вами опцию: ");
        scanf("%d", &ans);
        struct stack_node* top;
        struct stack_node* bin_top;
        switch (ans) {
        case 1:
            dstack_pop(st);
            break;
        case 2:
            top = st->top;
            bin_top = bin_st->top;
            st->top = top->prev;
            bin_st->top = top;
            top->prev = bin_top;
            break;
        default:
            puts("Выбрана неверная опция!\n");
            break;
        }
    } else {
        puts("Стек пуст! Удалять нечего!");
        read_key();
        return;
    }
}

void print_dstack(struct stack* pt)
{
    int len = 0;
    struct stack_node* p = pt->top;
    printf("\033[2J\033[H");
    if (dstack_is_empty(pt)) {
        puts("Стек пуст! Печатать нечего!");
        printf("Количество элементов в стеке: %ld\n", len);
        read_key();
        return;
    }
    printf("Стек: ");
    while (p != NULL) {
        printf("%d ", p->data);
        len++;
        p = p->prev;
    }
    printf("\nКоличество элементов в стеке: %ld\n", len);
    read_key();
}