#include "sdlist_dialog.h"

#include "readkey.h"
#include "sdlist.h"
#include <stdio.h>
#include <stdlib.h>

void sdlist_dialog_mainloop()
{
    int len, res;
    printf("\033[2J\033[H");
    printf("Введите размер списка: ");
    scanf("%d", &len);
    struct sdlist* li = new_sdlist(len);
    for (;;) {
        printf("\033[2J\033[H");
        sdlist_dialog_options();
        printf("Выберите предпочитаемую вами опцию: ");
        scanf("%d", &res);
        switch (res) {
        case 1:
            sdlist_dialog_add_element(li);
            break;
        case 2:
            sdlist_dialog_remove_element(li);
            break;
        case 3:
            sdlist_dialog_search_for_element(li);
            break;
        case 4:
            print_sdlist(li);
            read_key();
            break;
        default:
            puts("Выбрана неверная опция!");
            read_key();
            break;
        }
    }
}

void sdlist_dialog_options()
{
    puts("Выберите опцию:");
    puts("\t1. Добавить элемент в список");
    puts("\t2. Удалить элемент из списка");
    puts("\t3. Найти элемент в списке");
    puts("\t4. Вывести текущее состояние списка");
}

void sdlist_dialog_add_element(struct sdlist* li)
{
    int val;
    printf("\033[2J\033[H");
    if (sdlist_is_full(li)) {
        puts("Список заполнен! Освободите место, чтобы поместить туда что-либо!");
        read_key();
        return;
    }
    printf("Какое число вы бы хотели добавить в список: ");
    scanf("%d", &val);
    if (sdlist_is_empty(li)) {
        sdlist_push(li, val);
        printf("Элемент %d добавлен в список!\n", val);
    } else {
        switch_dialog_insert(li, val);
    }
    read_key();
}

void sdlist_dialog_remove_element(struct sdlist* li)
{
    int val, res;
    printf("\033[2J\033[H");
    if (sdlist_is_empty(li)) {
        puts("Список пуст! Нужен хотя бы один элемент, чтобы удалить его!");
        read_key();
        return;
    }
    printf("Какой элемент вы бы хотели удалить: ");
    scanf("%d", &val);
    res = sdlist_find(li, val);
    if (res == -1) {
        puts("Ошибка: запрашиваемый элемент не найден!");
        read_key();
        return;
    }
    sdlist_remove(li, res);
    printf("Элемент %d удален!\n", val);
    read_key();
}

void sdlist_dialog_search_for_element(struct sdlist* li)
{
    int query, res;
    printf("\033[2J\033[H");
    printf("Какой элемент вы бы хотели найти: ");
    scanf("%d", &query);
    res = sdlist_find(li, query);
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

void print_sdlist(struct sdlist* li)
{
    printf("\033[2J\033[H");
    printf("Текущее состояние списка: ");
    if (sdlist_is_empty(li)) {
        puts("список пуcт!");
        read_key();
        return;
    }
    int current = li->items[0].next_cell;
    while (current != -1) {
        printf("%d ", li->items[current].data);
        current = li->items[current].next_cell;
    }
    puts("");
}

void switch_dialog_insert(struct sdlist* li, int val)
{
    int target, opt;
    print_sdlist(li);
    printf("Какое число будем считать отправной точкой: ");
    scanf("%d", &target);
    target = sdlist_find(li, target);
    if (target == -1) {
        puts("Ошибка: запрашиваемый элемент не найден!");
        return;
    }
    puts("Выбрать опцию: ");
    puts("\t1. Добавить перед элементом");
    puts("\t2. Добавить после элемента");
    printf("Выберите опцию: ");
    scanf("%d", &opt);
    switch (opt) {
    case 1:
        sdlist_insert_before(li, val, target);
        break;
    case 2:
        sdlist_insert_after(li, val, target);
        break;
    default:
        puts("Выбрана неверная опция!");
        break;
    }
}