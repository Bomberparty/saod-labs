#include "saod_lab_4.h"

#include "readkey.h"
#include "slist.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

void slist_dialog_options()
{
    puts("\t1. Вывести текущее состояние списка");
    puts("\t2. Поиск элемента");
    puts("\t3. Добавление нового элемента");
    puts("\t4. Удаление элемента");
}

void print_slist(struct slist* li)
{
    printf("\033[2J\033[H");
    printf("Текущее состояние списка: ");
    if (slist_is_empty(li)) {
        printf("список пуст\n");
    } else {
        for (int i = 0; i < li->len; i++) {
            printf("%d ", li->items[i]);
        }
        puts("");
    }
    read_key();
}

void slist_dialog_search_element(struct slist* li)
{
    printf("\033[2J\033[H");
    printf("Какой элемент хотите найти: ");
    int value;
    scanf("%d", &value);
    int res = slist_find(li, value);
    if (res == -1) {
        puts("Данного элемента нет в списке!");
    } else {
        printf("Элемент %d присутствует в списке по индексу %d\n", li->items[res], res);
    }
    read_key();
}

void slist_dialog_add_element(struct slist* li)
{
    printf("\033[2J\033[H");
    if (slist_is_full(li)) {
        puts("Список заполнен! Удалите хотя бы один элемент, чтобы добавить новый.");
    } else {
        printf("Какой элемент вы хотели бы добавить в список: ");
        int elem;
        scanf("%d", &elem);
        slist_insert(li, elem);
    }
    read_key();
}

void slist_dialog_remove_element(struct slist* li)
{
    printf("\033[2J\033[H");
    if (slist_is_empty(li)) {
        puts("Список пуст! Добавьте хотя бы один элемент, чтобы было что удалять.");
    } else {
        printf("Какой элемент вы хотели бы удалить: ");
        int value;
        scanf("%d", &value);
        int res_idx = slist_find(li, value);
        if (res_idx == -1) {
            puts("Запрашиваемого вами элемента на удаление нет в списке!");
        } else {
            slist_remove(li, res_idx);
        }
    }
    read_key();
}

void lab_4_dialog_mainloop()
{
    printf("Введите размер списка: ");
    int size;
    scanf("%d", &size);
    struct slist* li = new_slist(size);
    while (1) {
        printf("\033[2J\033[H");
        puts("Выберите опцию:");
        slist_dialog_options();
        printf("Выберите желаемую опцию: ");
        int res;
        scanf("%d", &res);
        switch (res) {
        case 1:
            print_slist(li);
            break;
        case 2:
            slist_dialog_search_element(li);
            break;
        case 3:
            slist_dialog_add_element(li);
            break;
        case 4:
            slist_dialog_remove_element(li);
            break;
        default:
            puts("Выбрана неверная опция!");
            read_key();
            break;
        }
    }
}