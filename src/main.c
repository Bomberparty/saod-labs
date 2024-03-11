#include "ddlist_dialog.h"
#include "dlist_dialog.h"
#include "dqueue_dialog.h"
#include "dstack_dialog.h"
#include "sdlist_dialog.h"
#include "slist_dialog.h"
#include "squeue_dialog.h"

int main()
{
    int opt_i;
    puts("Список доступных опций:");
    puts("1. Динамический стек (тема 1, задание 4)");
    puts("2. Статическая очередь (тема 1, задание 5)");
    puts("3. Динамическая очередь (тема 1, задание 7)");
    puts("4. Статический список, 1 способ (тема 2, задание 2)");
    puts("5. Статический список, 2 способ (тема 2, задание 3)");
    puts("6. Динамический односвязный список (тема 2, задание 5)");
    puts("7. Динамический двусвязный список (тема 3, задание 1)");
    printf("Выберите опцию: ");
    scanf("%d", &opt_i);
    switch (opt_i) {
    case 1:
        printf("\033[2J\033[H");
        dstack_dialog_mainloop();
        break;
    case 2:
        printf("\033[2J\033[H");
        squeue_dialog_mainloop();
        break;
    case 3:
        printf("\033[2J\033[H");
        dqueue_dialog_mainloop();
        break;
    case 4:
        printf("\033[2J\033[H");
        slist_dialog_mainloop();
        break;
    case 5:
        printf("\033[2J\033[H");
        sdlist_dialog_mainloop();
        break;
    case 6:
        printf("\033[2J\033[H");
        dlist_dialog_mainloop();
        break;
    case 7:
        printf("\033[2J\033[H");
        ddlist_dialog_mainloop();
        break;
    default:
        break;
    }
}