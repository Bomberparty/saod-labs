#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void read_key()
{
    puts("Нажмите клавишу Enter, чтобы продолжить...");
    getchar();
    getchar();
}

struct hddlist_node {
    struct ddlist* data;
    char* key;
    struct hddlist_node* prev;
    struct hddlist_node* next;
};

struct hddlist {
    struct hddlist_node* first;
    int count;
};

struct ddlist_node {
    int* data;
    struct ddlist_node* prev;
    struct ddlist_node* next;
};

struct ddlist {
    struct ddlist_node* first;
    int count;
};

struct hddlist* new_hddlist()
{
    struct hddlist* pt = (struct hddlist*)malloc(sizeof(struct hddlist));
    pt->first = NULL;
    pt->count = 0;
    return pt;
}

struct hddlist_node* new_hddlist_node(struct ddlist* data, char* key, struct hddlist_node* prev, struct hddlist_node* next)
{
    struct hddlist_node* nd = (struct hddlist_node*)malloc(sizeof(struct hddlist_node));
    nd->data = data;
    nd->key = key;
    nd->prev = prev;
    nd->next = next;
    return nd;
}

int hddlist_is_empty(struct hddlist* pt)
{
    return pt->count == 0;
}

void hddlist_push(struct hddlist* pt, struct hddlist_node* data)
{
    if (hddlist_is_empty(pt)) {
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
    struct hddlist_node* last = pt->first->prev;
    last->next = data;
    pt->first->prev = data;
    data->next = pt->first;
    data->prev = last;
    pt->count++;
}

void hddlist_insert(struct hddlist* pt, struct hddlist_node* data, int index)
{
    struct hddlist_node* current = pt->first;
    if (index < 0) {
        for (int i = 0; i > index; i--)
            current = current->prev;
    } else {
        for (int i = 0; i < index; i++)
            current = current->next;
    }
    struct hddlist_node* cprev = current->prev;
    cprev->next = data;
    current->prev = data;
    data->prev = cprev;
    data->next = current;
    if (index == 0)
        pt->first = data;
    pt->count++;
}

struct hddlist_node* hddlist_remove(struct hddlist* pt, int index)
{
    struct hddlist_node* current = pt->first;
    for (int i = 0; i < index; i++)
        current = current->next;
    struct hddlist_node* cur_prev = current->prev;
    struct hddlist_node* cur_next = current->next;
    cur_prev->next = cur_next;
    cur_next->prev = cur_prev;
    if (index == 0)
        pt->first = cur_next;
    pt->count--;
    return current;
}

int hddlist_find(struct hddlist* pt, char* query, int (*compare)(const char*, const char*))
{
    struct hddlist_node* current = pt->first;
    for (int i = 0; i < pt->count; i++) {
        char* ckey = current->key;
        if (strcmp(ckey, query) == 0)
            return i;
        else
            current = current->next;
    }
    return -1;
}

struct ddlist* new_ddlist()
{
    struct ddlist* pt = (struct ddlist*)malloc(sizeof(struct ddlist));
    pt->first = NULL;
    pt->count = 0;
    return pt;
}

struct ddlist_node* new_ddlist_node(int* data, struct ddlist_node* prev, struct ddlist_node* next)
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

void lab_8_print_list(struct hddlist* li)
{
    printf("\033[2J\033[H");
    puts("Текущее состояние списков: ");
    if (hddlist_is_empty(li)) {
        puts("Списки пусты!");
        return;
    }
    struct hddlist_node* current = li->first;
    for (int i = 0; i < li->count; i++) {
        struct ddlist* current_list = current->data;
        printf("%s: [ ", current->key);
        struct ddlist_node* current_item = current_list->first;
        for (int j = 0; j < current_list->count; j++) {
            printf("%d", *current_item->data);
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

int* lab_8_search_for_element(struct hddlist* li, int* query)
{
    int* res = (int*)malloc(sizeof(int) * 2);
    struct hddlist_node* current = li->first;
    for (int i = 0; i < li->count; i++) {
        res[0] = i;
        res[1] = ddlist_find(current->data, query, lab_8_compare_ints);
        if (res[1] != -1) {
            printf("Элемент присутствует в списке \"%s\"!\n", current->key);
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

void lab_8_add_new_list(struct hddlist* head_list)
{
    int list_id, insert_after, opt_i;
    printf("\033[2J\033[H");
    struct ddlist* new_list = new_ddlist();
    char* key = (char*)malloc(sizeof(char) * 64);
    printf("Введите ключ нового добавляемого списка (-1 вернуться в меню): ");
    scanf("%63s", key);
    if (strcmp(key, "-1") == 0) {
        return;
    }
    struct hddlist_node* new_element = new_hddlist_node(new_list, key, NULL, NULL);
    if (hddlist_is_empty(head_list)) {
        hddlist_push(head_list, new_element);
    } else {
        for (;;) {
            printf("\033[2J\033[H");
            lab_8_print_list(head_list);
            printf("Введите ключ списка, который будет являться отправной точкой: ");
            char* key_buffer = (char*)malloc(sizeof(char) * 64);
            scanf("%63s", key_buffer);
            list_id = hddlist_find(head_list, key_buffer, strcmp);
            if (list_id != -1) {
                printf("Список \"%s\" найден", key_buffer);
                free(key_buffer);
                read_key();
                break;
            } else {
                puts("Списка с данным ключом не существует!");
                free(key_buffer);
                read_key();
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
                    hddlist_insert(head_list, new_element, list_id + 1);
                    break;
                } else {
                    hddlist_insert(head_list, new_element, list_id);
                    break;
                }
            }
        }
    }
    printf("Добавлен новый пустой список!\n");
}

void lab_8_add_element_to_the_list(struct hddlist* head_list)
{
    int index, opt_i, insert_after, list_id;
    if (hddlist_is_empty(head_list)) {
        printf("\033[2J\033[H");
        puts("Сначала создайте список внутри списка!");
        read_key();
        return;
    }
    struct hddlist_node* current = head_list->first;
    for (;;) {
        printf("\033[2J\033[H");
        lab_8_print_list(head_list);
        printf("Введите ключ списка, в который добавим элемент (-1 - вернуться в меню): ");
        char* key_buffer = (char*)malloc(sizeof(char) * 64);
        scanf("%63s", key_buffer);
        if (strcmp(key_buffer, "-1") == 0)
            return;
        list_id = hddlist_find(head_list, key_buffer, strcmp);
        free(key_buffer);
        if (list_id != -1) {
            puts("Список найден!");
            read_key();
            break;
        } else {
            puts("Списка с таким ключом не существует!");
            read_key();
        }
    }
    for (int i = 0; i < list_id; i++) {
        current = current->next;
    }
    for (;;) {
        printf("\033[2J\033[H");
        if (ddlist_is_empty(current->data))
            break;
        printf("Введите значение элемента, который будет являться отправной точкой: ");
        int* query = (int*)malloc(sizeof(int));
        scanf("%d", query);
        index = ddlist_find(current->data, (void*)query, lab_8_compare_ints);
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
        if (ddlist_is_empty(current->data))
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
    struct ddlist_node* new_element = new_ddlist_node(num, NULL, NULL);
    if (ddlist_is_empty(current->data)) {
        ddlist_push(current->data, new_element);
        return;
    }
    if (insert_after == 1)
        ddlist_insert(current->data, new_element, index + 1);
    else
        ddlist_insert(current->data, new_element, index);
}

void lab_8_delete_element(struct hddlist* head_list)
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
    struct hddlist_node* current_list = head_list->first;
    for (int i = 0; i < index[0]; i++)
        current_list = current_list->next;
    free(ddlist_remove(current_list->data, index[1]));
}

void lab_8_delete_list(struct hddlist* head_list)
{
    int list_id;
    for (;;) {
        printf("\033[2J\033[H");
        lab_8_print_list(head_list);
        printf("Введите ключ списка, который хотите удалить (-1 - вернуться в меню): ");
        char* key_buff = (char*)malloc(sizeof(char) * 64);
        scanf("%63s", key_buff);
        if (strcmp(key_buff, "-1") == 0) {
            return;
        }
        list_id = hddlist_find(head_list, key_buff, strcmp);
        if (list_id != -1) {
            printf("Список \"%s\" найден!", key_buff);
            free(key_buff);
            read_key();
            break;
        } else {
            puts("Список с данным ключом не найден!");
            free(key_buff);
            read_key();
        }
    }
    struct hddlist_node* current = head_list->first;
    for (int i = 0; i < list_id; i++)
        current = current->next;
    struct ddlist* current_list = current->data;
    while (current_list->count) {
        free(ddlist_remove(current_list, 0));
    }
    free(hddlist_remove(head_list, list_id));
}

void lab_8_dialog_mainloop()
{
    int opt_i;
    struct hddlist* head_list = new_hddlist();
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