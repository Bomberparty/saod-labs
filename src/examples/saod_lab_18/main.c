#include "myHashtable.h"
#include <stdio.h>

#define HT_SIZE 10

void print_dialog_options()
{
    puts("\t1. Создать новую хэш-таблицу");
    puts("\t2. Вывести текущую хэш-таблицу");
    puts("\t3. Найти значение по ключу");
}

void lab18_create_hashtable(myHashtable* self)
{
    if (self != NULL)
        delete_myHashtable(self);
    self = new_myHashtable(HT_SIZE);
    for (i32 i = 0; i < HT_SIZE; i++) {
        for (;;) {
            u8* buff = (u8*)malloc(sizeof(u8) * 128);
            printf("Введите %d-й ключ таблицы: ");
            scanf("%127s[^n]", buff);
            buff[127] = 0;
            if (!myHashtable_find(self, buff)) {
                myHashtable_set(self, buff);
                printf("Ключ %s успешно добавлен!\n", buff);
                break;
            } else {
                printf("Конфликт с ключом %s!\n");
                printf("Попробуйте ввести другой ключ вместо текущего!\n");
            }
        }
    }
}

void lab18_dialog_mainloop()
{
    myHashtable* ht = NULL;
    for (;;) {
        u32 opt_i;
        printf("Список доступных опций:\n");
        print_dialog_options();
        printf("Выберите предпочитаемую опцию: ");
        scanf("%d", &opt_i);
        switch (opt_i) {
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        default:
            break;
        }
    }
}

i32 main()
{
    return 0;
}