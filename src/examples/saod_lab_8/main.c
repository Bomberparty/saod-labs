#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

void read_key()
{
    puts("Нажмите клавишу Enter, чтобы продолжить...");
    getchar();
    getchar();
}

struct ddlist_node {
    void* data;
    struct ddlist_node* prev;
    struct ddlist_node* next;
};

struct ddlist {
    struct ddlist_node* first;
    int count;
};

struct ddlist* new_ddlist()
{
    struct ddlist* pt = (struct ddlist*)malloc(sizeof(struct ddlist));
    pt->first = NULL;
    pt->count = 0;
    return pt;
}

struct ddlist_node* new_ddlist_node(void* data, struct ddlist_node* prev, struct ddlist_node* next)
{
    struct ddlist_node* nd = (struct ddlist_node*)malloc(sizeof(struct ddlist_node));
    nd->data = data;
    nd->prev = prev;
    nd->next = next;
    return nd;
}

int ddlist_is_empty(struct ddlist* pt)
{
    return pt->count == 0;
}

void ddlist_push(struct ddlist* pt, struct ddlist_node* data)
{
    if (ddlist_is_empty(pt)) {
        pt->first = data;
        data->prev = data;
        data->next = data;
        pt->count++;
        return;
    }
    if (pt->count == 1) {
        pt->first->next = data;
        pt->first->prev = data;
        data->prev = pt->first;
        data->next = pt->first;
        pt->count++;
        return;
    }
    struct ddlist_node* last = pt->first->prev;
    last->next = data;
    pt->first->prev = data;
    data->next = pt->first;
    data->prev = last;
    pt->count++;
}

void ddlist_insert(struct ddlist* pt, struct ddlist_node* data, int index)
{
    struct ddlist_node* current = pt->first;
    if (index < 0) {
        for (int i = 0; i > index; i--)
            current = current->prev;
    } else {
        for (int i = 0; i < index; i++)
            current = current->next;
    }
    struct ddlist_node* cprev = current->prev;
    cprev->next = data;
    current->prev = data;
    data->prev = cprev;
    data->next = current;
    if (index == 0)
        pt->first = data;
    pt->count++;
}

struct ddlist_node* ddlist_remove(struct ddlist* pt, int index)
{
    struct ddlist_node* current = pt->first;
    for (int i = 0; i < index; i++)
        current = current->next;
    struct ddlist_node* cur_prev = current->prev;
    struct ddlist_node* cur_next = current->next;
    cur_prev->next = cur_next;
    cur_next->prev = cur_prev;
    if (index == 0)
        pt->first = cur_next;
    pt->count--;
    return current;
}

int ddlist_find(struct ddlist* pt, void* query, int (*compare)(void*, void*))
{
    struct ddlist_node* current = pt->first;
    for (int i = 0; i < pt->count; i++) {
        if (compare(current->data, query) == 0)
            return i;
        else
            current = current->next;
    }
    return -1;
}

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
        printf("%d: [ ", i);
        struct ddlist_node* current_item = current_list->first;
        for (int j = 0; j < current_list->count; j++) {
            printf("%d", *(int*)current_item->data);
            if (j < current_list->count - 1)
                printf(", ");
            current_item = current_item->next;
        }
        printf(" ], \n");
        current = current->next;
    }
}

int lab_8_compare_ints(void* a, void* b)
{
    return !(*(int*)a == *(int*)b);
}

int* lab_8_search_for_element(struct ddlist* li, int* query)
{
    int* res = (int*)malloc(sizeof(int) * 2);
    struct ddlist_node* current = li->first;
    for (int i = 0; i < li->count; i++) {
        res[0] = i;
        res[1] = ddlist_find((struct ddlist*)current->data, query, lab_8_compare_ints);
        if (res[1] != -1) {
            puts("Элемент присутствует в одном из списков!");
            read_key();
            return res;
        } else {
            current = current->next;
        }
    }
    puts("Элемент отсутствует в списках!");
    read_key();
    res[0] = -1;
    return res;
}

void lab_8_add_new_list(struct ddlist* head_list)
{
    int list_id, insert_after, opt_i;
    printf("\033[2J\033[H");
    struct ddlist* new_list = new_ddlist();
    struct ddlist_node* new_element = new_ddlist_node((void*)new_list, NULL, NULL);
    if (ddlist_is_empty(head_list)) {
        ddlist_push(head_list, new_element);
    } else {
        for (;;) {
            printf("\033[2J\033[H");
            lab_8_print_list(head_list);
            printf("Выберите порядковый номер списка, который будет являться отправной точкой (-1 - вернуться в меню): ");
            scanf("%d", &list_id);
            if (list_id == -1)
                return;
            if (list_id > head_list->count) {
                puts("Неверный порядковый номер!");
                read_key();
            } else {
                break;
            }
        }
        for (;;) {
            insert_after = -1;
            printf("\033[2J\033[H");
            puts("Выберите, с какой стороны добавить новый список:");
            puts("\t1. Вставить список до");
            puts("\t2. Вставить список после");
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
            if (insert_after == 1 || insert_after == 0) {
                if (insert_after) {
                    ddlist_insert(head_list, new_element, list_id + 1);
                    break;
                } else {
                    ddlist_insert(head_list, new_element, list_id);
                    break;
                }
            }
        }
    }
    printf("Добавлен новый пустой список!\n");
}

void lab_8_add_element_to_the_list(struct ddlist* head_list)
{
    int index, opt_i, insert_after, list_id;
    if (ddlist_is_empty(head_list)) {
        printf("\033[2J\033[H");
        puts("Сначала создайте список внутри списка!");
        read_key();
        return;
    }
    struct ddlist_node* current = head_list->first;
    for (;;) {
        printf("\033[2J\033[H");
        lab_8_print_list(head_list);
        printf("Выберите порядковый номер списка, в который добавим элемент (-1 - вернуться в меню): ");
        scanf("%d", &list_id);
        if (list_id == -1)
            return;
        if (list_id > head_list->count - 1) {
            puts("Неверный порядковый номер!");
            read_key();
        } else {
            break;
        }
    }
    for (int i = 0; i < list_id; i++)
        current = current->next;
    for (;;) {
        printf("\033[2J\033[H");
        if (ddlist_is_empty((struct ddlist*)current->data))
            break;
        printf("Введите значение элемента, который будет являться отправной точкой: ");
        int* query = (int*)malloc(sizeof(int));
        scanf("%d", query);
        index = ddlist_find((struct ddlist*)current->data, (void*)query, lab_8_compare_ints);
        if (index == -1) {
            puts("Такой элемент не найден! Попробуйте выбрать другой!");
            read_key();
        } else {
            printf("Элемент %d найден!\n", *query);
            read_key();
            break;
        }
    }
    for (;;) {
        insert_after = -1;
        printf("\033[2J\033[H");
        if (ddlist_is_empty((struct ddlist*)current->data))
            break;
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
    printf("\033[2J\033[H");
    printf("Введите значение, которое хотите вставить: ");
    int* num = (int*)malloc(sizeof(int));
    scanf("%d", num);
    struct ddlist_node* new_element = new_ddlist_node((void*)num, NULL, NULL);
    if (ddlist_is_empty((struct ddlist*)current->data)) {
        ddlist_push((struct ddlist*)current->data, new_element);
        return;
    }
    if (insert_after == 1)
        ddlist_insert((struct ddlist*)current->data, new_element, index + 1);
    else
        ddlist_insert((struct ddlist*)current->data, new_element, index);
}

void lab_8_delete_element(struct ddlist* head_list)
{
    int opt_i;
    int* index = (int*)malloc(sizeof(int) * 2);
    for (;;) {
        printf("\033[2J\033[H");
        lab_8_print_list(head_list);
        printf("Введите значение, которое хотите удалить: ");
        int* query = (int*)malloc(sizeof(int));
        scanf("%d", query);
        index = lab_8_search_for_element(head_list, query);
        printf("Вернуться в меню (1 - да, 0 (или любая другая цифра) - нет): ");
        scanf("%d", &opt_i);
        if (opt_i == 1)
            return;
        if (index[0] != -1) {
            break;
        }
    }
    struct ddlist_node* current_list = head_list->first;
    for (int i = 0; i < index[0]; i++)
        current_list = current_list->next;
    free(ddlist_remove((struct ddlist*)current_list->data, index[1]));
}

void lab_8_delete_list(struct ddlist* head_list)
{
    int list_id;
    for (;;) {
        printf("\033[2J\033[H");
        lab_8_print_list(head_list);
        printf("Выберите порядковый номер списка, который хотите удалить (-1 - вернуться в меню): ");
        scanf("%d", &list_id);
        if (list_id == -1)
            return;
        if (list_id > head_list->count - 1) {
            puts("Неверный порядковый номер списка! Введите заново!");
            read_key();
        } else {
            break;
        }
    }
    struct ddlist_node* current = head_list->first;
    for (int i = 0; i < list_id; i++)
        current = current->next;
    struct ddlist* current_list = (struct ddlist*)current->data;
    while (current_list->count) {
        free(ddlist_remove(current_list, 0));
    }
    free(ddlist_remove(head_list, list_id));
}

void lab_8_dialog_mainloop()
{
    int opt_i;
    struct ddlist* head_list = new_ddlist();
    int* query = (int*)malloc(sizeof(int));
    for (;;) {
        printf("\033[2J\033[H");
        lab_8_dialog_options();
        printf("Выберите предпочитаемую опцию: ");
        scanf("%d", &opt_i);
        switch (opt_i) {
        case 1:
            lab_8_print_list(head_list);
            read_key();
            break;
        case 2:
            printf("\033[2J\033[H");
            printf("Введите поисковый запрос: ");
            scanf("%d", query);
            lab_8_search_for_element(head_list, query);
            break;
        case 3:
            lab_8_add_new_list(head_list);
            read_key();
            break;
        case 4:
            lab_8_add_element_to_the_list(head_list);
            break;
        case 5:
            lab_8_delete_element(head_list);
            break;
        case 6:
            lab_8_delete_list(head_list);
            break;
        default:
            puts("Выбрана неверная опция!");
            read_key();
            break;
        }
    }
}

int main()
{
    lab_8_dialog_mainloop();
    return 0;
}