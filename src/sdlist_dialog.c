#include "sdlist_dialog.h"

void sdlist_dialog_mainloop()
{
    int len, res;
    printf("\033[2J\033[H");
    printf("Введите размер списка: ");
    scanf("%d", &len);
    struct sdlist* li = new_sdlist(len);
    for (;;) {
        printf("\033[2J\033[H");
        dialog_options();
        printf("Выберите предпочитаемую вами опцию: ");
        scanf("%d", &res);
        switch (res) {
        case 1:
            add_element(li);
            break;
        case 2:
            remove_element(li);
            break;
        case 3:
            search_for_element(li);
            break;
        case 4:
            print_sdlist(li);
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
}

void read_key()
{
    puts("Нажмите любую клавишу, чтобы продолжить...");
    getchar();
    getchar();
}

void add_element(struct sdlist* li)
{
    int el;
    printf("\033[2J\033[H");
    if (sdlist_is_full(li)) {
        puts("Список заполнен! Освободите место, чтобы поместить туда что-либо!");
        read_key();
        return;
    }
    printf("Какой элемент вы бы хотели добавить в список: ");
    scanf("%d", &el);
    sdlist_push(li, el);
    printf("Элемент %d добавлен в список!\n", el);
    read_key();
}

void remove_element(struct sdlist* li)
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

void search_for_element(struct sdlist* li)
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
    read_key();
}