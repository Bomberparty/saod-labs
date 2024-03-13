#include "dlist_dialog.h"

#include "dlist.h"
#include "readkey.h"
#include <stdio.h>
#include <stdlib.h>

void dlist_dialog_mainloop()
{
    int res;
    printf("\033[2J\033[H");
    struct dlist* li = new_dlist();
    struct dlist* bin_li = new_dlist();
    for (;;) {
        printf("\033[2J\033[H");
        dlist_dialog_options();
        printf("Выберите предпочитаемую вами опцию: ");
        scanf("%d", &res);
        switch (res) {
        case 1:
            dlist_dialog_add_element(li, bin_li);
            break;
        case 2:
            dlist_dialog_remove_element(li, bin_li);
            break;
        case 3:
            dlist_dialog_search_for_element(li);
            break;
        case 4:
            print_dlist(li);
            read_key();
            break;
        case 5:
            print_dlist(bin_li);
            read_key();
            break;
        default:
            puts("Выбрана неверная опция!");
            read_key();
            break;
        }
    }
}

void dlist_dialog_options()
{
    puts("Выберите опцию:");
    puts("\t1. Добавить элемент в список");
    puts("\t2. Удалить элемент из списка");
    puts("\t3. Найти элемент в списке");
    puts("\t4. Вывести текущее состояние списка");
    puts("\t5. Вывести текущее состояние вспомогательного списка");
}

void dlist_dialog_add_element(struct dlist* li, struct dlist* bin_li)
{
    int el, res, index, opt_i;
    printf("\033[2J\033[H");
    opt_i = 1;
    if (!dlist_is_empty(bin_li)) {
        printf("\t%d. Добавить элемент из вспомогательного cписка в конец\n", opt_i++);
        printf("\t%d. Вставить элемент из вспомогательного списка\n", opt_i++);
    }
    printf("\t%d. Добавить новый элемент в конец списка\n", opt_i++);
    printf("\t%d. Вставить элемент в список\n", opt_i++);
    printf("\t%d. Вернуться в главное меню\n", opt_i++);
    printf("Выберите предпочитаемую вами опцию: ");
    scanf("%d", &res);
    if (!dlist_is_empty(bin_li)) {
        switch (res) {
        case 1:
            dlist_dialog_push_element_to(li, bin_li);
            break;
        case 2:
            dlist_dialog_insert_element_to(li, bin_li);
            break;
        case 3:
            dlist_dialog_push_element(li);
            break;
        case 4:
            dlist_dialog_insert_element(li);
            break;
        case 5:
            return;
            break;
        default:
            puts("Выбрана неверная опция!");
            read_key();
            break;
        }
    } else {
        switch (res) {
        case 1:
            dlist_dialog_push_element(li);
            break;
        case 2:
            dlist_dialog_insert_element(li);
            break;
        case 3:
            return;
            break;
        default:
            puts("Выбрана неверная опция!");
            read_key();
            break;
        }
    }
}

void dlist_dialog_remove_element(struct dlist* li, struct dlist* bin_li)
{
    int opt_i, res, index, element;
    struct dlist_node* el;
    printf("\033[2J\033[H");
    if (dlist_is_empty(li)) {
        puts("Список пуст! Добавьте хотя бы один элемент, чтобы удалить его");
        read_key();
        return;
    }
    opt_i = 1;
    printf("\t%d. Удалить элемент навсегда\n", opt_i++);
    printf("\t%d. Переместить во вспомогательный список\n", opt_i++);
    printf("\t%d. Вернуться в главное меню\n", opt_i);
    printf("Выберите предпочитаемую вами опцию: ");
    scanf("%d", &res);
    switch (res) {
    case 1:
        print_dlist(li);
        printf("Какой бы вы хотели удалить элемент: ");
        scanf("%d", &element);
        index = dlist_find(li, element);
        if (index == -1) {
            puts("Ошибка: выбранный вами элемент не найден в списке!");
            read_key();
            return;
        }
        free(dlist_remove(li, index));
        break;
    case 2:
        print_dlist(li);
        printf("Какой бы вы хотели удалить элемент: ");
        scanf("%d", &element);
        index = dlist_find(li, element);
        if (index == -1) {
            puts("Ошибка: выбранный вами элемент не найден в списке!");
            read_key();
            break;
        }
        el = dlist_remove(li, index);
        el->next = NULL;
        dlist_push(bin_li, el);
        break;
    case 3:
        break;
    default:
        puts("Выбрана неверная опция!");
        read_key();
        break;
    }
}

void dlist_dialog_search_for_element(struct dlist* li)
{
    int query, res;
    printf("\033[2J\033[H");
    printf("Какой элемент вы бы хотели найти: ");
    scanf("%d", &query);
    res = dlist_find(li, query);
    if (res == -1) {
        puts("Запрашиваемый элемент не найден!");
        read_key();
        return;
    } else {
        printf("Элемент %d присутствует в списке!\n", query);
        read_key();
        return;
    }
}

void print_dlist(struct dlist* li)
{
    printf("\033[2J\033[H");
    struct dlist_node* current = li->first;
    printf("Текущее состояние списка: \n");
    if (dlist_is_empty(li)) {
        puts("список пуcт!");
        read_key();
        return;
    }
    for (int i = 0; i < li->count; i++) {
        printf(" %d | %d \n", i, current->data);
        if (i != li->count - 1)
            current = current->next;
    }
    puts("");
}

void dlist_dialog_push_element_to(struct dlist* li, struct dlist* bin_li)
{
    struct dlist_node* bin_last = dlist_remove(bin_li, (bin_li->count - 1));
    bin_last->next = NULL;
    dlist_push(li, bin_last);
}

void dlist_dialog_insert_element_to(struct dlist* li, struct dlist* bin_li)
{
    int index, opt;
    printf("Вспомогательный стек: \n");
    print_dlist(bin_li);
    struct dlist_node* bin_last = dlist_remove(bin_li, (bin_li->count - 1));
    bin_last->next = NULL;
    printf("Из стека выбран элемент %d\n", bin_last->data);
    printf("Основной список: \n");
    print_dlist(li);
    printf("Введите значение элемента, который будет отправной точкой: ");
    scanf("%d", &index);
    index = dlist_find(li, index);
    if (index == -1) {
        puts("Ошибка: заданный элемент не найден в списке!");
        read_key();
        return;
    }
    puts("Выберите опцию: ");
    puts("\t1. Вставить элемент до заданного ");
    puts("\t2. Вставить элемент после заданного ");
    printf("Выберите предпочитаемую вами опцию: ");
    scanf("%d", &opt);
    switch (opt) {
    case 1:
        dlist_insert(li, bin_last, index);
        break;
    case 2:
        dlist_insert(li, bin_last, index + 1);
        break;
    default:
        puts("Выбрана неверная опция!");
        read_key();
        break;
    }
}

void dlist_dialog_push_element(struct dlist* li)
{
    struct dlist_node* el = (struct dlist_node*)malloc(sizeof(struct dlist_node));
    el->next = NULL;
    printf("Введите элемент, который хотите добавить: ");
    scanf("%d", &(el->data));
    dlist_push(li, el);
}

void dlist_dialog_insert_element(struct dlist* li)
{
    int index, opt;
    struct dlist_node* el = (struct dlist_node*)malloc(sizeof(struct dlist_node));
    el->next = NULL;
    printf("Введите значение, которое хотите добавить: ");
    scanf("%d", &(el->data));
    print_dlist(li);
    printf("Введите значение элемента, который будет отправной точкой: ");
    scanf("%d", &index);
    index = dlist_find(li, index);
    if (index == -1) {
        puts("Ошибка: заданный элемент не найден!");
        read_key();
        return;
    }
    puts("Выберите опцию: ");
    puts("\t1. Вставить элемент до заданного ");
    puts("\t2. Вставить элемент после заданного ");
    printf("Выберите предпочитаемую вами опцию: ");
    scanf("%d", &opt);
    switch (opt) {
    case 1:
        dlist_insert(li, el, index);
        break;
    case 2:
        dlist_insert(li, el, index + 1);
        break;
    default:
        puts("Выбрана неверная опция!");
        read_key();
        break;
    }
}