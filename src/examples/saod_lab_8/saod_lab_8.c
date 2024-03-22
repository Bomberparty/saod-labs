#include "saod_lab_8.h"
#include "ddlist.h"
#include "readkey.h"
#include <stdio.h>

void lab_8_dialog_options()
{
    puts("Список доступных опций: ");
    puts("\t1. Вывод текущего состояния структуры");
    puts("\t2. Поиск заданного элемента");
    puts("\t3. Добавление нового связного списка");
    puts("\t4. Добавление нового элемента в связный список");
    puts("\t5. Удаление элемента из связного списка");
    puts("\t6. Удаление связного списка");
}

void lab_8_print_list(struct ddlist* li)
{
    printf("\033[2J\033[H");
    puts("Текущее состояние списков: ");
    struct ddlist_node* current = li->first;
    for (int i = 0; i < li->count; i++) {
        struct ddlist* current_list = (struct ddlist*)current->data;
        printf("[ ");
        struct ddlist_node* current_item = current_list->first;
        for (int j = 0; i < current_list->count; j++) {
            printf("%d", *(int*)current_item->data);
            if (j < current_list->count - 2)
                printf(", ");
            current_item = current_item->next;
        }
        printf("], \n");
        current = current->next;
    }
}

int lab_8_compare_ints(void* a, void* b)
{
    return !(*(int*)a == *(int*)b);
}

void lab_8_search_for_element(struct ddlist* li)
{
    int* query = (int*)malloc(sizeof(int));
    printf("\033[2J\033[H");
    printf("Введите поисковый запрос: ");
    scanf("%d", query);
    struct ddlist_node* current = li->first;
    for (int i = 0; i < li->count; i++) {
        if (ddlist_find((struct ddlist*)current->data, query, lab_8_compare_ints) != -1) {
            puts("Элемент присутствует в одном из списков!");
            read_key();
            return;
        } else {
            current = current->next;
        }
    }
    puts("Элемент отсутствует в списках!");
    read_key();
}

void lab_8_add_new_list(struct ddlist* head_list)
{
    printf("\033[2J\033[H");
    struct ddlist* new_list = new_ddlist();
    struct ddlist_node* new_element = new_ddlist_node((void*)new_list, NULL, NULL);
    ddlist_push(head_list, new_element);
    puts("Добавлен новый список!");
}

void lab_8_add_element_to_the_list(struct ddlist* head_list)
{
    int index, opt_i, insert_after;
    if (ddlist_is_empty(head_list)) {
        puts("Сначала создайте список внутри списка!");
        return;
    }
    int* query = (int*)malloc(sizeof(int));
    struct ddlist_node* current = head_list->first;
    for (;;) {
        printf("\033[2J\033[H");
        lab_8_print_list(head_list);
        printf("Введите значение элемента, который будет являться отправной точкой: ");
        scanf("%d", query);
        current = head_list->first;
        for (int i = 0; i < head_list->count; i++) {
            index = ddlist_find((struct ddlist*)current->data, (void*)query, lab_8_compare_ints);
            if (index == -1) {
                current = current->next;
                continue;
            } else {
                break;
            }
        }
        if (index == -1) {
            puts("Такой элемент не найден! Попробуйте выбрать другой!");
            read_key();
        } else {
            puts("Элемент найден!");
            break;
        }
    }
    for (;;) {
        insert_after = -1;
        printf("\033[2J\033[H");
        puts("Выберите, с какой стороны добавить элемент:");
        puts("\t1. Вставить элемент до");
        puts("\t2. Вставить элемент после");
        printf("Выберите предпочитаемую опцию: ");
        scanf("%d", &opt_i);
        switch (opt_i) {
        case 1:
            insert_after = 0;
            break;
        case 2:
            insert_after = 1;
            break;
        default:
            puts("Выбрана неверная опция!");
            read_key();
            break;
        }
        if (insert_after == 1 || insert_after == 0)
            break;
    }
    printf("Введите значение, которое хотите вставить: ");
    int* num = (int*)malloc(sizeof(int));
    scanf("%d", num);
    struct ddlist_node* new_element = new_ddlist_node((void*)num, NULL, NULL);
    ddlist_insert((struct ddlist*)current->data, new_element, index);
}

lab_8_delete_element(struct ddlist* head_list)
{
    printf("\033[2J\033[H");
    printf("Введите значение, которое хотите удалить: ");
    int* query = (int*)malloc(sizeof(int));
    scanf("%d", query);
}

void lab_8_dialog_mainloop()
{
    int opt_i;
    printf("\033[2J\033[H");
    lab_8_dialog_options();
    printf("Выберите предпочитаемую опцию: ");
    scanf("%d", &opt_i);
    struct ddlist* head_list = new_ddlist();
    switch (opt_i) {
    case 1:
        lab_8_print_list(head_list);
        read_key();
        break;
    case 2:
        lab_8_search_for_element(head_list);
        break;
    case 3:
        lab_8_add_new_list(head_list);
        break;
    case 4:
        lab_8_add_element_to_the_list(head_list);
        break;
    case 5:
        lab_8_delete_element(head_list);
        break;
    case 6:
        lab_8_delete_list();
        break;
    default:
        puts("Выбрана неверная опция!");
        read_key();
        break;
    }
}