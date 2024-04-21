#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct my_arr
{
    int *arr;
    int arr_size
} my_arr_t;

void bubble_sort(my_arr_t *self)
{
    int *arr = self->arr;
    int arr_size = self->arr_size;
    for (int i = arr_size - 1; i > 0; i--)
    {
        for (int j = 0; j < i; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void selection_sort(my_arr_t *self)
{
    int *arr = self->arr;
    int arr_size = self->arr_size;
    for (int i = 0; i < arr_size; i++)
    {
        int min = __INT_MAX__;
        int min_idx = 0;
        for (int j = i; j < arr_size; j++)
        {
            if (arr[j] < min)
            {
                min = arr[j];
                min_idx = j;
            }
        }
        int temp = arr[i];
        arr[i] = arr[min_idx];
        arr[min_idx] = temp;
    }
}

void insertion_sort(my_arr_t *self)
{
    int *arr = self->arr;
    int arr_size = self->arr_size;
    for (int i = 1; i < arr_size; i++)
    {
        int temp = arr[i];
        int j = i - 1;
        while (j > -1 && temp < arr[j])
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = temp;
    }
}

void shell_sort(my_arr_t *self)
{
    int *arr = self->arr;
    int arr_size = self->arr_size;
    for (int gap = arr_size / 2; gap > 0; gap /= 2)
    {
        for (int i = gap; i < arr_size; i += 1)
        {
            int temp = arr[i];
            int j;
            for (j = i; j >= gap && arr[j - gap] > temp; j -= gap)
                arr[j] = arr[j - gap];
            arr[j] = temp;
        }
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
}

my_arr_t *dialog_gen_arr()
{
    int arr_size = 0;
    printf("\033[2J\033[H");
    printf("Введите число элементов, которое будет в массиве: ");
    scanf("%d", &arr_size);
    my_arr_t *new_arr = (my_arr_t *)malloc(sizeof(my_arr_t));
    new_arr->arr = (int *)malloc(sizeof(int) * arr_size);
    new_arr->arr_size = arr_size;
    for (int i = 0; i < arr_size; i++)
    {
        new_arr->arr[i] = i;
    }
    for (int _ = 0; _ < arr_size; _++)
    {
        int e1 = rand() % arr_size;
        int e2 = rand() % arr_size;
        int temp = new_arr->arr[e1];
        new_arr->arr[e1] = new_arr->arr[e2];
        new_arr->arr[e2] = temp;
    }
    puts("Массив успешно создан!");
    read_key();
    return new_arr;
}

void dialog_print_arr(my_arr_t *self)
{
    printf("\033[2J\033[H");
    printf("Текущее состояние массива: ");
    for (int i = 0; i < self->arr_size; i++)
    {
        printf("%d ", self->arr[i]);
    }
    printf("\n");
    read_key();
}

void dialog_bubble_sort(my_arr_t *self)
{
    time_t t_start = time(0);
    bubble_sort(self);
    time_t t_end = time(0);
    printf("Массив был отсортирован методом пузырька за %f секунд!\n", difftime(t_end, t_start));
    read_key();
}

void dialog_sel_sort(my_arr_t *self)
{
    time_t t_start = time(0);
    bubble_sort(self);
    time_t t_end = time(0);
    printf("Массив был отсортирован методом выборки за %f секунд!\n", difftime(t_end, t_start));
    read_key();
}

void dialog_ins_sort(my_arr_t *self)
{
    time_t t_start = time(0);
    bubble_sort(self);
    time_t t_end = time(0);
    printf("Массив был отсортирован методом вставок за %f секунд!\n", difftime(t_end, t_start));
    read_key();
}

void lab_dialog_mainloop()
{
    int opt_val = 0;
    my_arr_t *arr = NULL;
    srand(time(0));
    for (;;)
    {
        printf("\033[2J\033[H");
        print_dialog_options();
        printf("Выберите опцию: ");
        scanf("%d", &opt_val);
        switch (opt_val)
        {
        case 1:
            if (arr != NULL)
            {
                free(arr->arr);
                free(arr);
            }
            arr = dialog_gen_arr();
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