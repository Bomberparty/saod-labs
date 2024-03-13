#include "ddlist_dialog.h"

#include "ddlist.h"
#include "readkey.h"
#include <stdio.h>
#include <stdlib.h>

void ddlist_dialog_mainloop()
{
    int res;
    printf("\033[2J\033[H");
    struct ddlist* li = new_ddlist();
    for (;;) {
        printf("\033[2J\033[H");
        ddlist_dialog_options();
        printf("Выберите предпочитаемую вами опцию: ");
        scanf("%d", &res);
        switch (res) {
        case 1:
            ddlist_dialog_add_element(li);
            break;
        case 2:
            ddlist_dialog_remove_element(li);
            break;
        case 3:
            ddlist_dialog_search_for_element(li);
            break;
        case 4:
            print_ddlist(li);
            read_key();
            break;
        case 5:
            print_ddlist_reverse(li);
            read_key();
            break;
        default:
            puts("Выбрана неверная опция!");
            read_key();
            break;
        }
    }
}

void ddlist_dialog_options()
{
    puts("Выберите опцию:");
    puts("\t1. Добавить элемент в список");
    puts("\t2. Удалить элемент из списка");
    puts("\t3. Найти элемент в списке");
    puts("\t4. Вывести текущее состояние списка");
    puts("\t5. Вывести текущее состояние списка в обратном порядке");
}

void ddlist_dialog_add_element(struct ddlist* li)
{
    int el, res, index;
    printf("\033[2J\033[H");
    printf("\t1. Добавить новый элемент в конец списка\n");
    printf("\t2. Вставить элемент в список\n");
    printf("\t3. Вернуться в главное меню\n");
    printf("Выберите предпочитаемую вами опцию: ");
    scanf("%d", &res);
    switch (res) {
    case 1:
        ddlist_dialog_push_element(li);
        break;
    case 2:
        ddlist_dialog_insert_element(li);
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

void ddlist_dialog_remove_element(struct ddlist* li)
{
    int index, element;
    printf("\033[2J\033[H");
    if (ddlist_is_empty(li)) {
        puts("Список пуст! Добавьте хотя бы один элемент, чтобы удалить его");
        read_key();
        return;
    }
    print_ddlist(li);
    printf("Какой бы вы хотели удалить элемент: ");
    scanf("%d", &element);
    index = ddlist_find(li, element);
    if (index == -1) {
        puts("Ошибка: выбранный вами элемент не найден!");
        read_key();
        return;
    }
    free(ddlist_remove(li, index));
}

void ddlist_dialog_search_for_element(struct ddlist* li)
{
    int query, res;
    printf("\033[2J\033[H");
    printf("Какой элемент вы бы хотели найти: ");
    scanf("%d", &query);
    res = ddlist_find(li, query);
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

void print_ddlist(struct ddlist* li)
{
    printf("\033[2J\033[H");
    struct ddlist_node* current = li->first;
    printf("Текущее состояние списка: \n");
    if (ddlist_is_empty(li)) {
        puts("список пуcт!");
        read_key();
        return;
    }
    for (int i = 0; i < li->count; i++) {
        printf(" %d | %d \n", i, current->data);
        current = current->next;
    }
    puts("");
}

void print_ddlist_reverse(struct ddlist* li)
{
    printf("\033[2J\033[H");
    struct ddlist_node* current = li->first->prev;
    printf("Текущее состояние списка в обратном порядке: \n");
    if (ddlist_is_empty(li)) {
        puts("список пуст!");
        read_key();
        return;
    }
    for (int i = li->count - 1; i >= 0; i--) {
        printf(" %d | %d \n", i, current->data);
        current = current->prev;
    }
    puts("");
}

void ddlist_dialog_push_element(struct ddlist* li)
{
    int data;
    printf("\033[2J\033[H");
    struct ddlist_node* el = new_ddlist_node(0, NULL, NULL);
    printf("Введите элемент, который хотите добавить: ");
    scanf("%d", &data);
    el->data = data;
    ddlist_push(li, el);
}

void ddlist_dialog_insert_element(struct ddlist* li)
{
    int target, data, opt;
    printf("\033[2J\033[H");
    struct ddlist_node* el = new_ddlist_node(0, NULL, NULL);
    printf("Введите элемент, который хотите добавить: ");
    scanf("%d", &data);
    el->data = data;
    print_ddlist(li);
    printf("Введите значение элемента, который будет отправной точкой: ");
    scanf("%d", &target);
    target = ddlist_find(li, target);
    if (target == -1) {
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
        ddlist_insert(li, el, target);
        break;
    case 2:
        ddlist_insert(li, el, target + 1);
        break;
    default:
        puts("Выбрана неверная опция!");
        read_key();
        break;
    }
}