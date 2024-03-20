#include "saod_lab_7.h"

#include "ddlist.h"
#include "readkey.h"
#include <stdio.h>
#include <stdlib.h>

// void ddlist_dialog_options()
// {
//     puts("Выберите опцию:");
//     puts("\t1. Добавить элемент в список");
//     puts("\t2. Удалить элемент из списка");
//     puts("\t3. Найти элемент в списке");
//     puts("\t4. Вывести текущее состояние списка");
//     puts("\t5. Вывести текущее состояние списка в обратном порядке");
// }

// void print_ddlist(struct ddlist* li)
// {
//     printf("\033[2J\033[H");
//     struct ddlist_node* current = li->first;
//     printf("Текущее состояние списка: ");
//     if (ddlist_is_empty(li)) {
//         puts("список пуcт!");
//         read_key();
//         return;
//     }
//     for (int i = 0; i < li->count; i++) {
//         printf("%d ", current->data);
//         current = current->next;
//     }
//     puts("");
// }

// void print_ddlist_reverse(struct ddlist* li)
// {
//     printf("\033[2J\033[H");
//     struct ddlist_node* current = li->first->prev;
//     printf("Текущее состояние списка в обратном порядке: ");
//     if (ddlist_is_empty(li)) {
//         puts("список пуст!");
//         read_key();
//         return;
//     }
//     for (int i = li->count - 1; i >= 0; i--) {
//         printf("%d ", current->data);
//         current = current->prev;
//     }
//     puts("");
// }

// void ddlist_dialog_push_element(struct ddlist* li)
// {
//     int data;
//     printf("\033[2J\033[H");
//     struct ddlist_node* el = new_ddlist_node(0, NULL, NULL);
//     printf("Введите элемент, который хотите добавить: ");
//     scanf("%d", &data);
//     el->data = data;
//     ddlist_push(li, el);
// }

// void ddlist_dialog_insert_element(struct ddlist* li)
// {
//     int target, data, opt;
//     printf("\033[2J\033[H");
//     struct ddlist_node* el = new_ddlist_node(0, NULL, NULL);
//     printf("Введите элемент, который хотите добавить: ");
//     scanf("%d", &data);
//     el->data = data;
//     print_ddlist(li);
//     printf("Введите значение элемента, который будет отправной точкой: ");
//     scanf("%d", &target);
//     target = ddlist_find(li, target);
//     if (target == -1) {
//         puts("Ошибка: заданный элемент не найден!");
//         read_key();
//         return;
//     }
//     puts("Выберите опцию: ");
//     puts("\t1. Вставить элемент до заданного ");
//     puts("\t2. Вставить элемент после заданного ");
//     printf("Выберите предпочитаемую вами опцию: ");
//     scanf("%d", &opt);
//     switch (opt) {
//     case 1:
//         ddlist_insert(li, el, target);
//         break;
//     case 2:
//         ddlist_insert(li, el, target + 1);
//         break;
//     default:
//         puts("Выбрана неверная опция!");
//         read_key();
//         break;
//     }
// }

// void ddlist_dialog_add_element(struct ddlist* li)
// {
//     printf("\033[2J\033[H");
//     if (ddlist_is_empty(li))
//         ddlist_dialog_push_element(li);
//     else
//         ddlist_dialog_insert_element(li);
// }

// void ddlist_dialog_remove_element(struct ddlist* li)
// {
//     int index, element;
//     printf("\033[2J\033[H");
//     if (ddlist_is_empty(li)) {
//         puts("Список пуст! Добавьте хотя бы один элемент, чтобы удалить его");
//         read_key();
//         return;
//     }
//     print_ddlist(li);
//     printf("Какой бы вы хотели удалить элемент: ");
//     scanf("%d", &element);
//     index = ddlist_find(li, element);
//     if (index == -1) {
//         puts("Ошибка: выбранный вами элемент не найден!");
//         read_key();
//         return;
//     }
//     free(ddlist_remove(li, index));
// }

// void ddlist_dialog_search_for_element(struct ddlist* li)
// {
//     int query, res;
//     printf("\033[2J\033[H");
//     printf("Какой элемент вы бы хотели найти: ");
//     scanf("%d", &query);
//     res = ddlist_find(li, query);
//     if (res == -1) {
//         puts("Запрашиваемый элемент не найден!");
//         read_key();
//         return;
//     } else {
//         printf("Элемент %d присутствует в списке!\n", query);
//         read_key();
//         return;
//     }
// }

void free_int(void* data)
{
    // Do nothing, since int values don't need to be freed
}

int compare_ints(void* a, void* b)
{
    return *(int*)a - *(int*)b;
}

void lab_7_dialog_mainloop()
{
    struct ddlist* list = new_ddlist(free_int);

    int data1 = 42;
    int data2 = 27;
    int data3 = 63;

    struct ddlist_node* node1 = new_ddlist_node(&data1, NULL, NULL);
    struct ddlist_node* node2 = new_ddlist_node(&data2, NULL, NULL);
    struct ddlist_node* node3 = new_ddlist_node(&data3, NULL, NULL);

    ddlist_push(list, node1);
    ddlist_push(list, node2);
    ddlist_push(list, node3);

    int query = 27;
    int index = ddlist_find(list, &query, compare_ints);
    printf("Index of %d: %d\n", query, index);

    struct ddlist_node* removed = ddlist_remove(list, index);
    printf("Removed node: %d\n", *(int*)removed->data);

    // Free the removed node (but not the data, since it's an int)
    free(removed);

    return;
}