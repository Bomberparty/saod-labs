#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct my_arr {
    int* arr;
    int arr_size;
} my_arr_t;

void bubble_sort(my_arr_t* self, int* c, int* s)
{
    int* arr = self->arr;
    int arr_size = self->arr_size;
    for (int i = arr_size - 1; i > 0; i--) {
        for (int j = 0; j < i; j++) {
            (*c)++;
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                (*s)++;
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void selection_sort(my_arr_t* self, int* c, int* s)
{

    int* arr = self->arr;
    int arr_size = self->arr_size;
    for (int i = 0; i < arr_size; i++) {
        int min = __INT_MAX__;
        int min_idx = 0;
        for (int j = i; j < arr_size; j++) {
            (*c)++;
            if (arr[j] < min) {
                min = arr[j];
                min_idx = j;
            }
        }
        if (!((min_idx - i) == 1 || (i - min_idx) == 1)) {
            int temp = arr[i];
            (*s)++;
            arr[i] = arr[min_idx];
            arr[min_idx] = temp;
        }
    }
}

void insertion_sort(my_arr_t* self, int* c, int* s)
{
    int* arr = self->arr;
    int arr_size = self->arr_size;
    for (int i = 1; i < arr_size; i++) {
        int temp = arr[i];
        (*s)++;
        int j = i - 1;
        while (j > -1 && temp < arr[j]) {
            (*c)++;
            arr[j + 1] = arr[j];
            (*s)++;
            j--;
        }
        (*s)++;
        arr[j + 1] = temp;
    }
    (*s) = (*s) / 3;
}

void read_key()
{
    puts("Нажмите Enter, чтобы продолжить...");
    getchar();
    getchar();
}

void print_dialog_options()
{
    puts("Список доступных опций:");
    puts("\t1. Генерация нового массива");
    puts("\t2. Вывод текущего состояния массива");
    puts("\t3. Сортировка массива пузырьком");
    puts("\t4. Сортировка массива методом выбора");
    puts("\t5. Сортировка массива методом вставок");
}

my_arr_t* dialog_gen_arr(int size, my_arr_t* arr_cpy)
{
    int arr_size = 0;
    printf("\033[2J\033[H");
    if (size > 0) {
        printf("Введите число элементов, которое будет в массиве: ");
        scanf("%d", &arr_size);
    } else {
        arr_size = arr_cpy->arr_size;
    }
    my_arr_t* new_arr = (my_arr_t*)malloc(sizeof(my_arr_t));
    new_arr->arr = (int*)malloc(sizeof(int) * arr_size);
    new_arr->arr_size = arr_size;
    if (size > 0) {
        for (int i = 0; i < arr_size; i++) {
            new_arr->arr[i] = i;
        }
        for (int _ = 0; _ < arr_size; _++) {
            int e1 = rand() % arr_size;
            int e2 = rand() % arr_size;
            int temp = new_arr->arr[e1];
            new_arr->arr[e1] = new_arr->arr[e2];
            new_arr->arr[e2] = temp;
        }
        puts("Массив успешно создан!");
        read_key();
    } else {
        for (int i = 0; i < arr_size; i++) {
            new_arr->arr[i] = arr_cpy->arr[i];
        }
    }
    return new_arr;
}

void dialog_print_arr(my_arr_t* self)
{
    printf("\033[2J\033[H");
    printf("Текущее состояние массива: ");
    for (int i = 0; i < self->arr_size; i++) {
        printf("%d ", self->arr[i]);
    }
    printf("\n");
    read_key();
}

void dialog_bubble_sort(my_arr_t* self)
{
    int c = 0;
    int s = 0;
    bubble_sort(self, &c, &s);
    printf("Массив был отсортирован методом пузырька!\n");
    printf("Количество операций сравнения - %d\n", c);
    printf("Количество пересылок - %d\n", s);
    read_key();
}

void dialog_sel_sort(my_arr_t* self)
{
    int c = 0;
    int s = 0;
    selection_sort(self, &c, &s);
    printf("Массив был отсортирован методом выборки!\n");
    printf("Количество операций сравнения - %d\n", c);
    printf("Количество пересылок - %d\n", s);
    read_key();
}

void dialog_ins_sort(my_arr_t* self)
{
    int c = 0;
    int s = 0;
    insertion_sort(self, &c, &s);
    printf("Массив был отсортирован методом вставок!\n");
    printf("Количество операций сравнения - %d\n", c);
    printf("Количество пересылок - %d\n", s);
    read_key();
}

void lab_dialog_mainloop()
{
    int opt_val = 0;
    my_arr_t* arr = NULL;
    srand(time(0));
    for (;;) {
        printf("\033[2J\033[H");
        print_dialog_options();
        printf("Выберите опцию: ");
        scanf("%d", &opt_val);
        my_arr_t* arr_cpy = NULL;
        switch (opt_val) {
        case 1:
            if (arr != NULL) {
                free(arr->arr);
                free(arr);
            }
            arr = dialog_gen_arr(1, NULL);
            break;
        case 2:
            dialog_print_arr(arr);
            break;
        case 3:
            arr_cpy = dialog_gen_arr(-1, arr);
            dialog_bubble_sort(arr_cpy);
            dialog_print_arr(arr_cpy);
            free(arr_cpy->arr);
            free(arr_cpy);
            break;
        case 4:
            arr_cpy = dialog_gen_arr(-1, arr);
            dialog_sel_sort(arr_cpy);
            dialog_print_arr(arr_cpy);
            free(arr_cpy->arr);
            free(arr_cpy);
            break;
        case 5:
            arr_cpy = dialog_gen_arr(-1, arr);
            dialog_ins_sort(arr_cpy);
            dialog_print_arr(arr_cpy);
            free(arr_cpy->arr);
            free(arr_cpy);
            break;
        default:
            break;
        }
    }
}

int main()
{
    lab_dialog_mainloop();
    return EXIT_SUCCESS;
}