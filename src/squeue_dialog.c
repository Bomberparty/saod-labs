#include "squeue_dialog.h"

void squeue_dialog_mainloop()
{
    printf("\033[2J\033[H");
    int ans;
    printf("Какой размер должен быть у очереди: ");
    scanf("%d", &ans);
    struct squeue* qu = new_squeue(ans);
    for (;;) {
        printf("\033[2J\033[H");
        puts("Что нужно сделать с очередью:");
        puts("\t1. Проверка пустоты");
        puts("\t2. Проверка заполненности очереди");
        puts("\t3. Добавление элемента в конец очереди");
        puts("\t4. Удаление элемента из начала очереди");
        puts("\t5. Вывод текущего состояния очереди");
        printf("Выберите предпочитаемую вами опцию: ");
        scanf("%d", &ans);
        switch (ans) {
        case 1:
            check_empty(qu);
            break;
        case 2:
            check_filled(qu);
            break;
        case 3:
            add_element_to_the_end(qu);
            break;
        case 4:
            delete_element_from_the_beginning(qu);
            break;
        case 5:
            print_squeue(qu);
            break;
        default:
            printf("\033[2J\033[H");
            puts("Выбрана неверная опция!");
            printf("Нажмите любую клавишу, чтобы продолжить...");
            getchar();
            getchar();
            break;
        }
    }
}

void check_empty(struct squeue* qu)
{
    printf("\033[2J\033[H");
    if (squeue_is_empty(qu))
        puts("Очередь пуста!");
    else
        puts("В очереди есть элементы!");
    printf("Нажмите любую клавишу, чтобы продолжить...");
    getchar();
    getchar();
}

void check_filled(struct squeue* qu)
{
    printf("\033[2J\033[H");
    if (squeue_is_full(qu))
        puts("Очередь заполнена!");
    else
        puts("В очереди еще есть место!");
    printf("Нажмите любую клавишу, чтобы продолжить...");
    getchar();
    getchar();
}

void add_element_to_the_end(struct squeue* qu)
{
    int ans;
    printf("\033[2J\033[H");
    if (squeue_is_full(qu)) {
        puts("Очередь заполнена! Новый элемент нельзя добавить, пока не освободится хотя бы одно место");
        printf("Нажмите любую клавишу, чтобы продолжить...");
        getchar();
        getchar();
        return;
    }
    printf("Введите число которое хотите добавить в очередь: ");
    scanf("%d", &ans);
    squeue_push(qu, ans);
}

void delete_element_from_the_beginning(struct squeue* qu)
{
    int elem;
    printf("\033[2J\033[H");
    if (squeue_is_empty(qu)) {
        puts("Очередь пуста! Удалять нечего!");
        printf("Нажмите любую клавишу, чтобы продолжить...");
        getchar();
        getchar();
        return;
    }
    elem = squeue_pop(qu);
    printf("Элемент %d удален из очереди!\n", elem);
    printf("Нажмите любую клавишу, чтобы продолжить...");
    getchar();
    getchar();
}

void print_squeue(struct squeue* qu)
{
    printf("\033[2J\033[H");
    if (squeue_is_empty(qu)) {
        puts("Очередь пуста! Печатать нечего!");
        printf("Нажмите любую клавишу, чтобы продолжить...");
        getchar();
        getchar();
        return;
    }
    printf("Очередь: ");
    int idx = qu->first;
    for (int i = 0; i < qu->len; i++) {
        if (idx == qu->items_size)
            idx = 0;
        printf("%d ", qu->items[idx++]);
    }
    printf("\nКоличество элементов в очереди: %d\n", qu->len);
    printf("Нажмите любую клавишу, чтобы продолжить...");
    getchar();
    getchar();
}