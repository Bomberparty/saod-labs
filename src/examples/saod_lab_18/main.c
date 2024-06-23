#include "myHashtable.h"
#include "readkey.h"
#include <stdio.h>
#include <string.h>

#define HT_SIZE 10

void print_dialog_options()
{
    puts("\t1. Создать новую хэш-таблицу");
    puts("\t2. Вывести текущую хэш-таблицу");
    puts("\t3. Найти значение по ключу");
}

myHashtable* lab18_create_hashtable()
{
    myHashtable* self = new_myHashtable(HT_SIZE);
    for (i32 i = 0; i < HT_SIZE; i++) {
        for (;;) {
            u8* buff = NULL;
            printf("Введите %d-й ключ таблицы: ", i);
            scanf("%ms", &buff);
            if (!myHashtable_find(self, buff)) {
                myHashtable_set(self, buff);
                printf("Ключ %s успешно добавлен!\n", buff);
                break;
            } else {
                printf("Конфликт с ключом %s!\n", self->items[myHashtable_hash(self, buff)]);
                printf("Попробуйте ввести другой ключ вместо текущего!\n");
            }
        }
    }
    printf("\033[2J\033[H");
    printf("Таблица успещно заполнена!\n");
    read_key();
    return self;
}

void lab18_print_hashtable(myHashtable* self)
{
    if (self == NULL) {
        printf("Таблица пуста!\n");
        read_key();
        return;
    }
    printf("Текущее состояние таблицы элементов:\n");
    for (i32 i = 0; i < self->size; i++)
        printf("\t%d: ключ %s\n", i, self->items[i]);
    read_key();
}

void lab18_find_val(myHashtable* self)
{
    u8* buff = NULL;
    printf("Введите ключ, который вы хотите найти: ");
    scanf("%ms", &buff);
    if (myHashtable_find(self, buff) && strcmp(buff, self->items[myHashtable_hash(self, buff)]) == 0) {
            printf("Ключ %s находится в таблице по индексу %d\n", buff, myHashtable_hash(self, buff));
    } else {
        printf("Такого ключа нет в таблице!\n");
    }
    read_key();
}

void lab18_dialog_mainloop()
{
    myHashtable* ht = NULL;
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
            if (ht != NULL) {
                delete_myHashtable(ht);
                ht = NULL;
            }
            ht = lab18_create_hashtable();
            break;
        case 2:
            printf("\033[2J\033[H");
            lab18_print_hashtable(ht);
            break;
        case 3:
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