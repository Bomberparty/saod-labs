#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARR_SIZE 10

#define INDEX_IS_OCCUPIED -2
#define TABLE_IS_FULL -3

typedef struct simple_hash_table {
    char** arr;
} simple_ht_t;

simple_ht_t* new_simple_ht_t()
{
    simple_ht_t* ptr = (simple_ht_t*)malloc(sizeof(simple_ht_t));
    ptr->arr = (char**)malloc(sizeof(char*) * ARR_SIZE);
    return ptr;
}

void delete_simple_ht_t(simple_ht_t* self)
{
    free(self->arr);
    free(self);
}

int get_hash(char* key)
{
    int index = 0;
    size_t length = strlen(key);
    for (int i = 0; i <= (int)length; i++) {
        index += (int)key[i];
        i++;
    }
    return index % ARR_SIZE;
}

int simple_ht_t_set(simple_ht_t* self, char* key, char* data)
{
    if (self->arr[get_hash(key)] != NULL)
        return INDEX_IS_OCCUPIED;
    for (int i = 0; i < ARR_SIZE; i++) {
        if (self->arr[i] == NULL) {
            int plus = 0;
            while (self->arr[get_hash(key)] != NULL) {
                char* new_key = (char*)malloc(sizeof(key) + sizeof(char));
                int i = 0;
                while (key[i] != '\0') {
                    new_key[i] = key[i];
                    i++;
                }
                new_key[i + 1] = '+';
                new_key[i + 2] = '\0';
                char* temp = key;
                key = new_key;
                free(temp);
                plus++;
            }
            self->arr[get_hash(key)] = strcpy((char*)malloc(sizeof(char) * (strlen(data) + 1)), data);
            return plus;
        }
    }
    return TABLE_IS_FULL;
}

char* simple_ht_t_get(simple_ht_t* self, char* key)
{
    return self->arr[get_hash(key)];
}

char* simple_ht_t_remove(simple_ht_t* self, char* key)
{
    char* res = self->arr[get_hash(key)];
    self->arr[get_hash(key)] = NULL;
    return res;
}

void lab_18_dialog_options()
{
    puts("Выберите опцию:");
    puts("\t1. Создать хэш-таблицу");
    puts("\t2. Произвести поиск");
    puts("\t3. Отобразить таблицу");
}

void dialog_gen_ht(simple_ht_t* self)
{
    if (self != NULL)
        delete_simple_ht_t(self);
    self = new_simple_ht_t();
    for (int i = 0; i < ARR_SIZE; i++) {
        for (;;) {
            char* key = (char*)malloc(sizeof(char) * 64);
            char* val = (char*)malloc(sizeof(char) * 64);
            printf("Введите %d-й ключ: ", i + 1);
            scanf("%s", &key);
            printf("Введите %d-е значение: ", i + 1);
            scanf("%s", &val);
            int res = simple_ht_t_set(self, key, val);
            if (res == INDEX_IS_OCCUPIED)
                printf("Значение с ключом %s уже существует! Введите другой ключ.\n", key);
            if (res > 0) {
                printf("Ключ оказался коллизионным! Добавлено %d вспомогательных знаков \"+\"", res);
                break;
            }
            if (res == 0) {
                printf("Значение по ключу %s успешно добавлено!", key);
                break;
            }
        }
    }
}

void dialog_search_ht(simple_ht_t* self)
{
    printf("\033[2J\033[H");
    char* search_key;
    printf("Введите ключ для поиска: ");
    scanf("%s", search_key);
    char* res = simple_ht_t_get(self, search_key);
    printf("Результат поиска: %s\n", res);
}

void dialog_print_table(simple_ht_t* self)
{
}

void lab_18_dialog_mainloop()
{
    int ans;
    simple_ht_t* ht = NULL;
    for (;;) {
        printf("\033[2J\033[H");
        lab_18_dialog_options();
        printf("Выберите опцию: ");
        scanf("%d", &ans);
        switch (ans) {
        case 1:
            dialog_gen_ht(ht);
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

int main()
{
    lab_18_dialog_mainloop();
    return EXIT_SUCCESS;
}