#include "dstack_dialog.h"

void dstack_dialog_mainloop()
{
    struct stack* st = new_dstack();
    struct stack* bin_st = new_dstack();
    int ans;
    char end;
    printf("\033[2J\033[H");
    for (;;) {
        puts("Что нужно сделать со стеком: ");
        puts("\t1. Проверка пустоты");
        puts("\t2. Добавление элемента на вершину стека");
        puts("\t3. Добавление n случайно сгенерированных значений");
        puts("\t4. Удаление элемента с вершины стека");
        puts("\t5. Вывод текущего состояния стека на экран");
        puts("\t6. Вывод содержимого вспомогательного стека");
        printf("Выберите предпочитаемую вами опцию: ");
        scanf("%d", &ans);
        switch (ans) {
        case 1:
            check_empty(st);
            break;

        case 2:
            switch_add_el(st, bin_st);
            break;

        case 3:
            generate_n_els(st, 10, 1000);
            break;

        case 4:
            switch_del_el(st, bin_st);
            break;
        case 5:
            print_dstack(st);
            break;

        case 6:
            print_dstack(bin_st);

            break;

        default:
            printf("\033[2J\033[H");
            puts("Выбрана неверная опция!");
            printf("Нажмите любую клавишу чтобы прододжить...");
            end = getchar();
            end = getchar();
            break;
        }
        printf("\033[2J\033[H");
    }
}

void check_empty(struct stack* st)
{
    char end = 0;
    for (;;) {
        printf("\033[2J\033[H");
        if (dstack_is_empty(st))
            puts("Стек пуст!");
        else
            puts("В стеке есть элементы!");
        printf("Нажмите любую клавишу, чтобы продолжить...");
        end = getchar();
        end = getchar();
        if (end) {
            return;
        }
    }
}

void switch_add_el(struct stack* st, struct stack* bin_st)
{
    int ans;
    int temp;
    printf("\033[2J\033[H");
    if (!(dstack_is_empty(bin_st))) {
        puts("1. Добавить элемент из вспомогательного стека");
        puts("2. Добавить новый элемент на вершину стека");
        printf("Выберите предпочитаемую вами опцию: ");
        scanf("%ld", &ans);
        switch (ans) {
        case 1:
            struct stack_node* top = st->top;
            struct stack_node* bin_top = bin_st->top;
            bin_st->top = bin_top->prev;
            st->top = bin_top;
            bin_top->prev = top;
            return;
        case 2:
            printf("Введите число которое хотите добавить в стек: ");
            {
                int ans;
                scanf("%d", &ans);
                dstack_push(st, ans);
            }
            return;
        default:
            puts("Выбрана неверная опция!");
            return;
        }
        return;
    }
    printf("Введите число которое хотите добавить в стек: ");
    {
        int ans;
        scanf("%d", &ans);
        dstack_push(st, ans);
    }
    return;
}

void generate_n_els(struct stack* st, int min, int max)
{
    srand(time(0));
    int ans;
    printf("\033[2J\033[H");
    printf("Введите количество элементов, которые хотите сгенерировать: ");
    scanf("%d", &ans);
    for (int i = 0; i < ans; ++i) {
        int* rnd = (int*)malloc(sizeof(int));
        *rnd = rand() % (max - min + 1) + min;
        dstack_push(st, *rnd);
        free(rnd);
    }
}

void switch_del_el(struct stack* st, struct stack* bin_st)
{
    int ans;
    printf("\033[2J\033[H");
    if (!(dstack_is_empty(st))) {
        puts("1. Удалить элемент из стека навсегда");
        puts("2. Переместить во вспомогательный стек");
        printf("Выберите предпочитаемую вами опцию: ");
        scanf("%d", &ans);
        switch (ans) {
        case 1:
            dstack_pop(st);
            return;
        case 2:
            struct stack_node* top = st->top;
            struct stack_node* bin_top = bin_st->top;
            st->top = top->prev;
            bin_st->top = top;
            top->prev = bin_top;
            return;
        default:
            puts("Выбрана неверная опция!\n");
            return;
        }
    } else {
        puts("Стек пуст! Удалять нечего!");
        printf("Нажмите любую клавишу, чтобы продолжить...");
        getchar();
        getchar();
        return;
    }
}

void print_dstack(struct stack* pt)
{
    int len = 0;
    struct stack_node* p = pt->top;
    printf("\033[2J\033[H");
    if (dstack_is_empty(pt)) {
        puts("Стек пуст! Печатать нечего!");
        printf("Количество элементов в стеке: %ld\n", len);
        printf("Нажмите любую клавишу, чтобы продолжить...");
        getchar();
        getchar();
        return;
    }
    printf("Стек: ");
    while (p != NULL) {
        printf("%d ", p->data);
        len++;
        p = p->prev;
    }
    printf("\nКоличество элементов в стеке: %ld\n", len);
    printf("Нажмите любую клавишу, чтобы продолжить...");
    getchar();
    getchar();
}