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

// Функция для сравнения двух списков целых чисел
int compare_int_lists(void* a, void* b)
{
    struct ddlist* list_a = (struct ddlist*)a;
    struct ddlist* list_b = (struct ddlist*)b;

    // Если количество элементов в списках различается, они не равны
    if (list_a->count != list_b->count) {
        return list_a->count - list_b->count;
    }

    // Сравнить элементы списков по порядку
    struct ddlist_node* current_a = list_a->first;
    struct ddlist_node* current_b = list_b->first;
    for (int i = 0; i < list_a->count; i++) {
        int* data_a = (int*)current_a->data;
        int* data_b = (int*)current_b->data;
        if (*data_a != *data_b) {
            return *data_a - *data_b;
        }
        current_a = current_a->next;
        current_b = current_b->next;
    }

    // Если все элементы совпадают, списки равны
    return 0;
}

void lab_7_dialog_mainloop()
{
    // Создать полиморфный список для хранения списков целых чисел
    struct ddlist* list_of_lists = new_ddlist();

    // Создать несколько списков целых чисел
    struct ddlist* int_list1 = new_ddlist(free);
    int_list1->count = 3;
    int_list1->first = new_ddlist_node(malloc(sizeof(int)), NULL, NULL);
    *(int*)(int_list1->first->data) = 1;
    int_list1->first->next = new_ddlist_node(malloc(sizeof(int)), int_list1->first, NULL);
    *(int*)(int_list1->first->next->data) = 2;
    int_list1->first->next->next = new_ddlist_node(malloc(sizeof(int)), int_list1->first->next, int_list1->first);
    *(int*)(int_list1->first->next->next->data) = 3;
    int_list1->first->prev = int_list1->first->next->next;

    struct ddlist* int_list2 = new_ddlist(free);
    int_list2->count = 2;
    int_list2->first = new_ddlist_node(malloc(sizeof(int)), NULL, NULL);
    *(int*)(int_list2->first->data) = 4;
    int_list2->first->next = new_ddlist_node(malloc(sizeof(int)), int_list2->first, NULL);
    *(int*)(int_list2->first->next->data) = 5;
    int_list2->first->next->prev = int_list2->first;
    int_list2->first->prev = int_list2->first->next;

    // Добавить списки целых чисел в полиморфный список
    struct ddlist_node* node1 = new_ddlist_node(int_list1, NULL, NULL);
    struct ddlist_node* node2 = new_ddlist_node(int_list2, NULL, NULL);
    ddlist_push(list_of_lists, node1);
    ddlist_push(list_of_lists, node2);

    // Найти индекс списка [4, 5] в полиморфном списке
    int query_index = ddlist_find(list_of_lists, int_list2, compare_int_lists);
    printf("Index of [4, 5]: %d\n", query_index);

    // Удалить список [4, 5] из полиморфного списка
    struct ddlist_node* removed_node = ddlist_remove(list_of_lists, query_index);
    printf("Removed node data: ");
    struct ddlist* removed_list = (struct ddlist*)removed_node->data;
    struct ddlist_node* current = removed_list->first;
    for (int i = 0; i < removed_list->count; i++) {
        printf("%d ", *(int*)current->data);
        current = current->next;
    }
    printf("\n");

    // Освободить память, занятую удаленным узлом полиморфного списка
    free(removed_node);

    return;
}