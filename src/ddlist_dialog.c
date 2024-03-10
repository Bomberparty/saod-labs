#include "ddlist_dialog.h"

void ddlist_dialog_mainloop()
{
    int res;
    printf("\033[2J\033[H");
    struct ddlist* li = new_ddlist();
    struct ddlist* bin_li = new_ddlist();
    for (;;) {
        printf("\033[2J\033[H");
        dialog_options();
        printf("Выберите предпочитаемую вами опцию: ");
        scanf("%d", &res);
        switch (res) {
        case 1:
            add_element(li, bin_li);
            break;
        case 2:
            remove_element(li, bin_li);
            break;
        case 3:
            search_for_element(li);
            break;
        case 4:
            print_ddlist(li);
            break;
        case 5:
            print_ddlist(bin_li);
            break;
        default:
            puts("Выбрана неверная опция!");
            read_key();
            break;
        }
    }
}

void dialog_options()
{
    puts("Выберите опцию:");
    puts("\t1. Добавить элемент в список");
    puts("\t2. Удалить элемент из списка");
    puts("\t3. Найти элемент в списке");
    puts("\t4. Вывести текущее состояние списка");
    puts("\t5. Вывести текущее состояние вспомогательного списка");
}

void read_key()
{
    puts("Нажмите любую клавишу, чтобы продолжить...");
    getchar();
    getchar();
}

void add_element(struct ddlist* li, struct ddlist* bin_li)
{
    int el, res, index, opt_i;
    printf("\033[2J\033[H");
    opt_i = 1;
    if (!ddlist_is_empty(bin_li)) {
        printf("\t%d. Добавить элемент из вспомогательного cписка в конец\n", opt_i++);
        printf("\t%d. Вставить элемент из вспомогательного списка\n", opt_i++);
    }
    printf("\t%d. Добавить новый элемент в конец списка\n", opt_i++);
    printf("\t%d. Вставить элемент в список (для начала узнайте текущее состояние списка)\n", opt_i++);
    printf("\t%d. Вернуться в главное меню\n", opt_i++);
    printf("Выберите предпочитаемую вами опцию: ");
    scanf("%d", &res);
    if (!ddlist_is_empty(bin_li)) {
        switch (res) {
        case 1:
            push_element_to(li, bin_li);
            break;
        case 2:
            insert_element_to(li, bin_li);
            break;
        case 3:
            push_element(li);
            break;
        case 4:
            insert_element(li);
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
            push_element(li);
            break;
        case 2:
            insert_element(li);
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

void remove_element(struct ddlist* li, struct ddlist* bin_li)
{
    int opt_i, res, index, element;
    struct ddlist_node* el;
    printf("\033[2J\033[H");
    if (ddlist_is_empty(li)) {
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
        printf("Какой бы вы хотели удалить элемент: ");
        scanf("%d", &element);
        index = ddlist_find(li, element);
        if (index == -1) {
            puts("Ошибка: выбранный вами элемент не найден!");
            read_key();
            return;
        }
        free(ddlist_remove(li, index));
        break;
    case 2:
        printf("Какой бы вы хотели удалить элемент: ");
        scanf("%d", &element);
        index = ddlist_find(li, element);
        if (index == -1) {
            puts("Ошибка: выбранный вами элемент не найден!");
            read_key();
            return;
        }
        el = ddlist_remove(li, index);
        el->next = NULL;
        ddlist_push(bin_li, el);
        break;
    case 3:
        break;
    default:
        puts("Выбрана неверная опция!");
        read_key();
        break;
    }
}

void search_for_element(struct ddlist* li)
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
        if (i != li->count - 1)
            current = current->next;
    }
    puts("");
    read_key();
}

void push_element_to(struct ddlist* li, struct ddlist* bin_li)
{
    struct ddlist_node* bin_last = ddlist_remove(bin_li, (bin_li->count - 1));
    bin_last->next = NULL;
    ddlist_push(li, bin_last);
}

void insert_element_to(struct ddlist* li, struct ddlist* bin_li)
{
    int index;
    struct ddlist_node* bin_last = ddlist_remove(bin_li, (bin_li->count - 1));
    bin_last->next = NULL;
    printf("Введите индекс, на который вы хотите вставить элемент: ");
    scanf("%d", &index);
    ddlist_insert(li, bin_last, index);
}

void push_element(struct ddlist* li)
{
    struct ddlist_node* el = (struct ddlist_node*)malloc(sizeof(struct ddlist_node));
    el->next = NULL;
    printf("Введите элемент, который хотите добавить: ");
    scanf("%d", &(el->data));
    ddlist_push(li, el);
}

void insert_element(struct ddlist* li)
{
    int index;
    struct ddlist_node* el = (struct ddlist_node*)malloc(sizeof(struct ddlist_node));
    el->next = NULL;
    printf("Введите элемент, который хотите добавить: ");
    scanf("%d", &(el->data));
    printf("Введите индекс, на который хотите вставить элемент: ");
    scanf("%d", &index);
    ddlist_insert(li, el, index);
}