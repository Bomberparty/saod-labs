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

void ddlist_dialog_options()
{
    puts("Выберите опцию:");
    puts("\t1. Добавить элемент в список");
    puts("\t2. Удалить элемент из списка");
    puts("\t3. Найти элемент в списке");
    puts("\t4. Вывести текущее состояние списка");
    puts("\t5. Вывести текущее состояние списка в обратном порядке");
}

int lab_7_compare_ints(void* a, void* b)
{
    return !(*(int*)a == *(int*)b);
}

void print_ddlist(struct ddlist* li)
{
    printf("\033[2J\033[H");
    struct ddlist_node* current = li->first;
    printf("Текущее состояние списка: ");
    if (ddlist_is_empty(li)) {
        puts("список пуcт!");
        read_key();
        return;
    }
    for (int i = 0; i < li->count; i++) {
        printf("%d ", *(int*)current->data);
        current = current->next;
    }
    puts("");
}

void print_ddlist_reverse(struct ddlist* li)
{
    printf("\033[2J\033[H");
    struct ddlist_node* current = li->first->prev;
    printf("Текущее состояние списка в обратном порядке: ");
    if (ddlist_is_empty(li)) {
        puts("список пуст!");
        read_key();
        return;
    }
    for (int i = li->count - 1; i >= 0; i--) {
        printf("%d ", *(int*)current->data);
        current = current->prev;
    }
    puts("");
}

void ddlist_dialog_push_element(struct ddlist* li)
{
    printf("\033[2J\033[H");
    printf("Введите элемент, который хотите добавить: ");
    int* data = (int*)malloc(sizeof(int));
    scanf("%d", data);
    struct ddlist_node* element = new_ddlist_node((void*)data, NULL, NULL);
    ddlist_push(li, element);
}

void ddlist_dialog_insert_element(struct ddlist* li)
{
    int opt, target;
    printf("\033[2J\033[H");
    printf("Введите значение, которое хотите добавить в список: ");
    int* data = (int*)malloc(sizeof(int));
    scanf("%d", data);
    struct ddlist_node* el = new_ddlist_node((void*)data, NULL, NULL);
    print_ddlist(li);
    printf("Введите значение элемента, который будет отправной точкой: ");
    int* target_f = (int*)malloc(sizeof(int));
    scanf("%d", target_f);
    target = ddlist_find(li, (void*)target_f, lab_7_compare_ints);
    free(target_f);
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

void ddlist_dialog_add_element(struct ddlist* li)
{
    printf("\033[2J\033[H");
    if (ddlist_is_empty(li))
        ddlist_dialog_push_element(li);
    else
        ddlist_dialog_insert_element(li);
}

void ddlist_dialog_remove_element(struct ddlist* li)
{
    int index;
    printf("\033[2J\033[H");
    if (ddlist_is_empty(li)) {
        puts("Список пуст! Добавьте хотя бы один элемент, чтобы удалить его");
        read_key();
        return;
    }
    print_ddlist(li);
    printf("Какой бы вы хотели удалить элемент: ");
    int* element = (int*)malloc(sizeof(int));
    scanf("%d", element);
    index = ddlist_find(li, (void*)element, lab_7_compare_ints);
    if (index == -1) {
        puts("Ошибка: выбранный вами элемент не найден!");
        read_key();
        return;
    }
    free(ddlist_remove(li, index));
    free(element);
}

void ddlist_dialog_search_for_element(struct ddlist* li)
{
    int res;
    printf("\033[2J\033[H");
    printf("Какой элемент вы бы хотели найти: ");
    int* query = (int*)malloc(sizeof(int));
    scanf("%d", query);
    res = ddlist_find(li, (void*)query, lab_7_compare_ints);
    if (res == -1) {
        puts("Запрашиваемый элемент не найден!");
        read_key();
        return;
    } else {
        printf("Элемент %d присутствует в списке!\n", *query);
        read_key();
        return;
    }
}

void lab_7_dialog_mainloop()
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

int main()
{
    lab_7_dialog_mainloop();
    return 0;
}