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
    _Bool is_slice_s;
    int num_of_keys;
} my_arr_t;

typedef struct my_node {
    int data;
    struct my_node* next;
} mynode_t;

typedef struct my_list {
    mynode_t* first;
    mynode_t* last;
} my_list_t;

mynode_t* new_node(int data, mynode_t* next)
{
    mynode_t* ptr = (mynode_t*)malloc(sizeof(mynode_t));
    ptr->data = data;
    ptr->next = next;
    return ptr;
}

my_list_t* new_my_list()
{
    my_list_t* ptr = (my_list_t*)malloc(sizeof(my_list_t));
    ptr->first = NULL;
    ptr->last = NULL;
    return ptr;
}

_Bool my_list_is_empty(my_list_t* self)
{
    return (self->first == NULL) && (self->last == NULL);
}

void my_list_append(my_list_t* self, mynode_t* data)
{
    if (my_list_is_empty(self)) {
        self->first = data;
        self->last = data;
        return;
    }
    mynode_t* p_last = self->last;
    p_last->next = data;
    self->last = data;
}

mynode_t* my_list_pop_first(my_list_t* self)
{
    if (!my_list_is_empty(self)) {
        mynode_t* res = self->first;
        if (self->first == self->last) {
            self->first = NULL;
            self->last = NULL;
        } else {
            self->first = res->next;
        }
        return res;
    }
    return NULL;
}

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
            arr[i] = arr[min_idx];
            arr[min_idx] = temp;
            (*s)++;
        }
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
            (*s)++;
            arr[j + 1] = arr[j];
            j--;
        }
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
            while (j > -1 && temp < arr[j]) {
                (*c)++;
                arr[j + step] = arr[j];
                (*s)++;
                j -= step;
            }
            arr[j + step] = temp;
        }
    }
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

void simple_pocket_sort(my_arr_t* self, int* c, int* s)
{
    int* arr = self->arr;
    int arr_size = self->arr_size;
    int* pocket = (int*)malloc(sizeof(int) * arr_size);
    for (int i = 0; i < arr_size; i++) {
        pocket[arr[i]] = arr[i];
        (*s)++;
    }
    self->arr = pocket;
    free(arr);
}

void simple_pocket_sort_wo_extra(my_arr_t* self, int* c, int* s)
{
    int* arr = self->arr;
    int arr_size = self->arr_size;
    for (int i = 0; i < arr_size; i++) {
        while (arr[i] != i) {
            (*c)++;
            int temp = arr[i];
            arr[i] = arr[temp];
            arr[temp] = temp;
            (*s)++;
        }
    }
}

void pocket_sort_repetition(my_arr_t* self, int* c, int* s)
{
    int* arr = self->arr;
    int arr_size = self->arr_size;
    my_list_t** pocket = (my_list_t**)malloc(sizeof(my_list_t*) * self->num_of_keys);
    for (int i = 0; i < self->num_of_keys; i++)
        pocket[i] = new_my_list();
    for (int i = 0; i < arr_size; i++) {
        my_list_append(pocket[arr[i]], new_node(arr[i], NULL));
        (*s)++;
    }
    int* new_arr = (int*)malloc(sizeof(int) * arr_size);
    int pock_num = 0;
    for (int i = 0; i < arr_size; i++) {
        if (my_list_is_empty(pocket[pock_num]))
            pock_num++;
        mynode_t* rem = my_list_pop_first(pocket[pock_num]);
        new_arr[i] = rem->data;
        (*s)++;
        free(rem);
    }
    self->arr = new_arr;
    free(arr);
    free(pocket);
}

void radix_sort_base_10(my_arr_t* self, int* c, int* s)
{
    int arr_size = self->arr_size;
    int iter_size = (int)log10(arr_size);
    for (int i = 0; i <= iter_size; i++) {
        int* arr = self->arr;
        int* new_arr = (int*)malloc(sizeof(int) * arr_size);
        my_list_t** pocket = (my_list_t**)malloc(sizeof(my_list_t*) * 10);
        for (int j = 0; j < 10; j++)
            pocket[j] = new_my_list();
        for (int j = 0; j < arr_size; j++) {
            int po_index = ((int)log10(arr[j]) < i) ? 0 : (int)(fmod(arr[j] / pow(10, i), 10));
            my_list_t* lpo = pocket[po_index];
            my_list_append(lpo, new_node(arr[j], NULL));
            (*s)++;
        }
        int pock_num = 0;
        for (int i = 0; i < arr_size; i++) {
            if (my_list_is_empty(pocket[pock_num]))
                pock_num++;
            mynode_t* rem = my_list_pop_first(pocket[pock_num]);
            new_arr[i] = rem->data;
            (*s)++;
            free(rem);
        }
        self->arr = new_arr;
        free(arr);
        free(pocket);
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
    puts("\t9. Генерация массива с повторениями");
    puts("\t10. Сортировка массива методом простой карманной сортировки");
    puts("\t11. Сортировка массива методом простой карманной сортировки без доп. памяти");
    puts("\t12. Сортировка массива (пункт 9) методом карманной сортировки с повторениями");
    puts("\t13. Сортировка массива методом поразрядной сортировки");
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

my_arr_t* dialog_gen_arr_reps(int size, my_arr_t* arr_cpy)
{
    int arr_size = 0;
    int keys = 0;
    if (size > 0) {
        printf("\033[2J\033[H");
        printf("Введите число элементов, которое будет в массиве (n): ");
        scanf("%d", &arr_size);
        for (;;) {
            printf("Введите количество уникальных элементов, которое будет в массиве (k < n): ");
            scanf("%d", &keys);
            if (keys < arr_size) {
                break;
            } else {
                puts("Неверный ввод! Попробуйте еще раз!");
            }
        }
    } else {
        arr_size = arr_cpy->arr_size;
        keys = arr_cpy->num_of_keys;
    }
    my_arr_t* new_arr = (my_arr_t*)malloc(sizeof(my_arr_t));
    new_arr->arr = (int*)malloc(sizeof(int) * arr_size);
    new_arr->arr_size = arr_size;
    new_arr->is_slice_s = 0;
    new_arr->num_of_keys = keys;
    if (size > 0) {
        for (int i = 0; i < arr_size; i++) {
            new_arr->arr[i] = i % keys;
        }
        for (int i = 0; i < arr_size; i++) {
            int e1 = rand() % arr_size;
            int e2 = rand() % arr_size;
            int temp = new_arr->arr[e1];
            new_arr->arr[e1] = new_arr->arr[e2];
            new_arr->arr[e2] = temp;
        }
        puts("Массив успешно создан!");
        read_key();
    } else {
        for (int i = 0; i < arr_cpy->arr_size; i++) {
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

void dialog_simple_pocket_sort(my_arr_t* self)
{
    int c = 0;
    int s = 0;
    simple_pocket_sort(self, &c, &s);
    printf("Массив был отсортирован методом простой карманной сортировки!\n");
    printf("Количество операций сравнения - %d\n", c);
    printf("Количество пересылок - %d\n", s);
    read_key();
}

void dialog_simple_pocket_sort_wo_extra(my_arr_t* self)
{
    int c = 0;
    int s = 0;
    simple_pocket_sort_wo_extra(self, &c, &s);
    printf("Массив был отсортирован методом простой карманной сортировки без доп. памяти!\n");
    printf("Количество операций сравнения - %d\n", c);
    printf("Количество пересылок - %d\n", s);
    read_key();
}

void dialog_pocket_sort_repetition(my_arr_t* self)
{
    int c = 0;
    int s = 0;
    pocket_sort_repetition(self, &c, &s);
    printf("Массив был отсортирован методом карманной сортировки с повторениями!\n");
    printf("Количество операций сравнения - %d\n", c);
    printf("Количество пересылок - %d\n", s);
    read_key();
}

void dialog_radix_sort(my_arr_t* self)
{
    int c = 0;
    int s = 0;
    radix_sort_base_10(self, &c, &s);
    printf("Массив был отсортирован методом поразрядной сортировки!\n");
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
        my_arr_t* arr_reps = NULL;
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
            dialog_bubble_sort(arr);
            break;
        case 4:
            arr_cpy = dialog_gen_arr(-1, arr);
            dialog_sel_sort(arr_cpy);
            dialog_print_arr(arr_cpy);
            free(arr_cpy);
            break;
        case 5:
            arr_cpy = dialog_gen_arr(-1, arr);
            dialog_ins_sort(arr_cpy);
            dialog_print_arr(arr_cpy);
            free(arr_cpy);
            break;
        case 6:
            arr_cpy = dialog_gen_arr(-1, arr);
            dialog_shell_sort(arr_cpy);
            dialog_print_arr(arr_cpy);
            free(arr_cpy);
            break;
        case 7:
            arr_cpy = dialog_gen_arr(-1, arr);
            dialog_quick_sort(arr_cpy);
            dialog_print_arr(arr_cpy);
            free(arr_cpy);
            break;
        case 8:
            arr_cpy = dialog_gen_arr(-1, arr);
            dialog_pyram_sort(arr_cpy);
            dialog_print_arr(arr_cpy);
            free(arr_cpy);
            break;
        case 9:
            if (arr != NULL) {
                free(arr->arr);
                free(arr);
            }
            arr = dialog_gen_arr_reps(1, NULL);
            break;
        case 10:
            arr_cpy = dialog_gen_arr(-1, arr);
            dialog_print_arr(arr_cpy);
            dialog_simple_pocket_sort(arr_cpy);
            dialog_print_arr(arr_cpy);
            free(arr_cpy);
            break;
        case 11:
            arr_cpy = dialog_gen_arr(-1, arr);
            dialog_print_arr(arr_cpy);
            dialog_simple_pocket_sort_wo_extra(arr_cpy);
            dialog_print_arr(arr_cpy);
            free(arr_cpy);
            break;
        case 12:
            arr_reps = dialog_gen_arr_reps(1, NULL);
            arr_cpy = dialog_gen_arr_reps(-1, arr_reps);
            dialog_print_arr(arr_cpy);
            dialog_pocket_sort_repetition(arr_cpy);
            dialog_print_arr(arr_cpy);
            free(arr_cpy);
            break;
        case 13:
            arr_cpy = dialog_gen_arr(-1, arr);
            dialog_print_arr(arr_cpy);
            dialog_radix_sort(arr_cpy);
            dialog_print_arr(arr_cpy);
            free(arr_cpy);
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