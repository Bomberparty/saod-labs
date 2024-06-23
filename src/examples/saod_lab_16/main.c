#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct my_arr {
    int* arr;
    int arr_size;
    int is_slice_s;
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
        int temp = arr[i];
        (*s)++;
        arr[i] = arr[min_idx];
        arr[min_idx] = temp;
    }
}

void insertion_sort(my_arr_t* self, int* c, int* s)
{
    int* arr = self->arr;
    int arr_size = self->arr_size;
    for (int i = 1; i < arr_size; i++) {
        int temp = arr[i];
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
}

void shell_sort(my_arr_t* self, int* c, int* s)
{
    int* arr = self->arr;
    int arr_size = self->arr_size;
    for (int num = (int)log2((double)arr_size); num > 0; num--) {
        int step = (int)pow(2.0, (double)num) - 1;
        for (int i = step + 1; i < arr_size; i++) {
            int temp = arr[i];
            int j = i - step;
            (*s)++;
            while (j > -1 && temp < arr[j]) {
                (*c)++;
                arr[j + step] = arr[j];
                (*s)++;
                j -= step;
            }
            arr[j + step] = temp;
            (*s)++;
        }
    }
    (*s) = (*s) / 3;
}

void quick_sort(my_arr_t* self, int left, int right, int* c, int* s)
{
    int* arr = self->arr;
    int i = left;
    int j = right;
    int middle = arr[(left + right) / 2];
    while (i <= j) {
        while (arr[i] < middle) {
            (*c)++;
            i++;
        }
        while (arr[j] > middle) {
            (*c)++;
            j--;
        }
        if (i <= j) {
            int temp = arr[i];
            arr[i] = arr[j];
            (*s)++;
            arr[j] = temp;
            i++;
            j--;
        }
    }
    if (left < j)
        quick_sort(self, left, j, c, s);
    if (i < right)
        quick_sort(self, i, right, c, s);
}

void sito_sort(my_arr_t* self, int al, int ar, int* c, int* s)
{
    int* arr = self->arr;
    int i = al;
    int j = 2 * al;
    int x = arr[al];
    if ((j < ar) && (arr[j + 1] > arr[j])) {
        (*c)++;
        j++;
    }
    while ((j <= ar) && (arr[j] > x)) {
        (*c)++;
        arr[i] = arr[j];
        (*s)++;
        i = j;
        j *= 2;
        if ((j < ar) && (arr[j + 1] > arr[j])) {
            (*c)++;
            j++;
        }
    }
    arr[i] = x;
}

void heap_sort(my_arr_t* self, int* c, int* s)
{
    int* arr = self->arr;
    int arr_size = self->arr_size;
    int left = ((arr_size / 2) - 1);
    int right = arr_size - 1;
    while (left > 0) {
        left--;
        sito_sort(self, left, right, c, s);
    }
    while (right > 0) {
        int temp = arr[0];
        arr[0] = arr[right];
        (*s)++;
        arr[right] = temp;
        right--;
        sito_sort(self, left, right, c, s);
    }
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
    puts("\t6. Сортировка массива методом Шелла");
    puts("\t7. Сортировка массива методом быстрой сортировки");
    puts("\t8. Сортировка массива методом пирамидальной сортировки");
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
    bubble_sort(self, &c, &s);
    printf("Массив был отсортирован методом выборки!\n");
    printf("Количество операций сравнения - %d\n", c);
    printf("Количество пересылок - %d\n", s);
    read_key();
}

void dialog_ins_sort(my_arr_t* self)
{
    int c = 0;
    int s = 0;
    bubble_sort(self, &c, &s);
    printf("Массив был отсортирован методом вставок!\n");
    printf("Количество операций сравнения - %d\n", c);
    printf("Количество пересылок - %d\n", s);
    read_key();
}

void dialog_shell_sort(my_arr_t* self)
{
    int c = 0;
    int s = 0;
    shell_sort(self, &c, &s);
    printf("Массив был отсортирован методом Шелла!\n");
    printf("Количество операций сравнения - %d\n", c);
    printf("Количество пересылок - %d\n", s);
    read_key();
}

void dialog_quick_sort(my_arr_t* self)
{
    int c = 0;
    int s = 0;
    quick_sort(self, 0, self->arr_size - 1, &c, &s);
    printf("Массив был отсортирован методом быстрой сортировки!\n");
    printf("Количество операций сравнения - %d\n", c);
    printf("Количество пересылок - %d\n", s);
    read_key();
}

void dialog_pyram_sort(my_arr_t* self)
{
    int c = 0;
    int s = 0;
    heap_sort(self, &c, &s);
    printf("Массив был отсортирован методом пирамидальной сортировки!\n");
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
            dialog_bubble_sort(arr);
            break;
        case 4:
            dialog_sel_sort(arr);
            break;
        case 5:
            dialog_ins_sort(arr);
            break;
        case 6:
            dialog_shell_sort(arr);
            break;
        case 7:
            dialog_quick_sort(arr);
            break;
        case 8:
            dialog_pyram_sort(arr);
            break;
        default:
            printf("Неправильный ввод!\n");
            read_key();
            break;
        }
    }
}

int main()
{
    lab_dialog_mainloop();
    return EXIT_SUCCESS;
}