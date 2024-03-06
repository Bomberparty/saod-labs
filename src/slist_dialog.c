#include "slist_dialog.h"

void read_key()
{
    puts("Нажмите любую клавишу, чтобы продолжить...");
    getchar();
    getchar();
}

void print_options()
{
    puts("\t1. Вывести текущее состояние списка");
    puts("\t2. Поиск элемента");
    puts("\t3. Добавление нового элемента");
    puts("\t4. Удаление элемента");
    printf("Выберите желаемую опцию: ");
}

void print_list(struct slist* li)
{
    int i;
    printf("\033[2J\033[H");
    printf("Текущее состояние списка: ");
    if (slist_is_empty(li)) {
        printf("cписок пуст\n");
        read_key();
        return;
    }
    for (i = 0; i < li->len; i++) {
        printf("%d ", li->items[i]);
    }
    puts("");
    read_key();
}

void search_for_element(struct slist* li)
{
    int res, value;
    printf("\033[2J\033[H");
    printf("Какой элемент хотите найти: ");
    scanf("%d", &value);
    res = slist_find(li, value);
    if (res == -1) {
        puts("Данного элемента нет в списке!");
        read_key();
        return;
    } else {
        printf("Элемент %d присутствует в списке по индексу %d\n", li->items[res], res);
        read_key();
    }
}

void add_element(struct slist* li)
{
    int elem;
    printf("\033[2J\033[H");
    if (slist_is_full(li)) {
        puts("Список заполнен! Удалите хотя бы один элемент, чтобы добавить новый.");
        read_key();
        return;
    }
    printf("Какой элемент вы хотели бы добавить в список: ");
    scanf("%d", &elem);
    slist_insert(li, elem);
    return;
}

void delete_element(struct slist* li)
{
    int res_idx, value;
    printf("\033[2J\033[H");
    if (slist_is_empty(li)) {
        puts("Список пуст! Добавьте хотя бы один элемент, чтобы было что удалять.");
        read_key();
        return;
    }
    printf("Какой элемент вы хотели бы удалить: ");
    scanf("%d", &value);
    res_idx = slist_find(li, value);
    if (res_idx == -1) {
        puts("Запрашиваемого вами элемента на удаление нет в списке!");
        read_key();
        return;
    }
    slist_remove(li, res_idx);
}

void slist_dialog_mainloop()
{
    int size, res;
    printf("Введите размер списка: ");
    scanf("%d", &size);
    struct slist* li = new_slist(size);
    for (;;) {
        printf("\033[2J\033[H");
        puts("Выберите опцию:");
        print_options();
        scanf("%d", &res);
        switch (res) {
        case 1:
            print_list(li);
            break;
        case 2:
            search_for_element(li);
            break;
        case 3:
            add_element(li);
            break;
        case 4:
            delete_element(li);
            break;
        default:
            puts("Выбрана неверная опция!");
            read_key();
            break;
        }
    }
}