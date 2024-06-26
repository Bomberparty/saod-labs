#include "myHashtable.h"
#include "readkey.h"
#include <stdio.h>
#include <string.h>

void print_dialog_options()
{
    puts("\t1. Добавить ключ в хэш-таблицу");
    puts("\t2. Удаление ключа из хэш-таблицы");
    puts("\t3. Вывести текущую хэш-таблицу");
    puts("\t4. Найти значение по ключу");
}

void lab18_append_key(myHashtable* self)
{
    u8* buff = NULL;
    i32 cmp = 0;
    printf("Введите значение нового ключа: ");
    scanf("%ms", &buff);
    _Bool op_res = myHashtable_set(self, buff, &cmp);
    if (op_res) {
        printf("Ключ %s успешно добавлен!\n", buff);
    } else {
        printf("Ошибка добавления: добавление уже существующего ключа!\n");
    }
    printf("Количество сравнений: %d\n", cmp);
    read_key();
}

void lab18_delete_key(myHashtable* self)
{
    if (self == NULL) {
        printf("Таблица пуста! Искать нечего!\n");
        read_key();
        return;
    }
    if (self->count == 0) {
        printf("Таблица пуста! Искать нечего!\n");
        read_key();
        return;
    }
    u8* buff = NULL;
    printf("Введите ключ удаляемой вершины: ");
    scanf("%ms", &buff);
    u64 hash = myHashtable_hash(self, buff);
    _Bool op_res = myHashtable_remove(self, buff);
    if (op_res)
        printf("Ключ %s успешно удалён!\n", buff);
    else
        printf("Ошибка: не найден ключ для удаления!\n");
    read_key();
}

void lab18_print_hashtable(myHashtable* self)
{
    if (self->count == 0 || self == NULL) {
        printf("Таблица пуста!\n");
        read_key();
        return;
    }
    printf("Текущее состояние таблицы элементов:\n");
    for (i32 i = 0; i < self->size; i++) {
        printf("\t%d: ", i);
        if (self->items[i].data == NULL) {
            printf("(null)\n");
        } else {
            printf("ячейка: %s ", self->items[i].data);
            if (self->items[i].conflicts != NULL && !myList_is_empty(self->items[i].conflicts)) {
                printf("список: ");
                myNode* current = self->items[i].conflicts->first;
                while (current != NULL) {
                    printf("%s ", current->data);
                    current = current->next;
                }
            }
            printf("\n");
        }
    }
    read_key();
}

void lab18_find_val(myHashtable* self)
{
    u8* buff = NULL;
    i32 cmp = 0;
    printf("Введите ключ, который вы хотите найти: ");
    scanf("%ms", &buff);
    if (myHashtable_find(self, buff, &cmp)) {
        printf("Ключ %s найден в таблице\n", buff);
        printf("Количество сравнений для поиска: %d \n", cmp);
    } else {
        printf("Такого ключа нет в таблице!\n");
    }
    read_key();
}

void lab18_dialog_mainloop()
{
    myHashtable* ht = NULL;
    u32* ht_size = (u32*)malloc(sizeof(u32));
    printf("\033[2J\033[H");
    while ((*ht_size) == 0) {
        printf("Введите размер хэш-таблицы: ");
        scanf("%d", ht_size);
    }
    ht = new_myHashtable((*ht_size));
    printf("Таблица успешно создана!\n");
    free(ht_size);
    read_key();
    for (;;) {
        u32 opt_i = 0;
        printf("\033[2J\033[H");
        printf("Список доступных опций:\n");
        print_dialog_options();
        printf("Выберите предпочитаемую опцию: ");
        scanf("%d", &opt_i);
        switch (opt_i) {
        case 1:
            printf("\033[2J\033[H");
            lab18_append_key(ht);
            break;
        case 2:
            printf("\033[2J\033[H");
            lab18_delete_key(ht);
            break;
        case 3:
            printf("\033[2J\033[H");
            lab18_print_hashtable(ht);
            break;
        case 4:
            printf("\033[2J\033[H");
            lab18_find_val(ht);
            break;
        default:
            printf("Неверный ввод!\n");
            read_key();
            break;
        }
    }
}

i32 main()
{
    lab18_dialog_mainloop();
    return 0;
}