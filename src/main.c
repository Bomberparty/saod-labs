// #include "dlist_dialog.h"
#include "ddlist.c"
#include <stdio.h>

#ifdef DSTACK_DIALOG_H
#define dialog_mainloop dstack_dialog_mainloop()
#endif
#ifdef SQUEUE_DIALOG_H
#define dialog_mainloop squeue_dialog_mainloop()
#endif
#ifdef DQUEUE_DIALOG_H
#define dialog_mainloop dqueue_dialog_mainloop()
#endif
#ifdef SLIST_DIALOG_H
#define dialog_mainloop slist_dialog_mainloop()
#endif
#ifdef SDLIST_DIALOG_H
#define dialog_mainloop sdlist_dialog_mainloop()
#endif
#ifdef DLIST_DIALOG_H
#define dialog_mainloop dlist_dialog_mainloop()
#endif

int main()
{
    // dialog_mainloop;
    /* Тест функции new_ddlist */
    struct ddlist* pt = new_ddlist();
    /* Тест фнукции ddlist_push */
    ddlist_push(pt, new_ddlist_node(100, NULL, NULL));
    ddlist_push(pt, new_ddlist_node(101, NULL, NULL));
    ddlist_push(pt, new_ddlist_node(102, NULL, NULL));
    struct ddlist_node* current = pt->first;
    for (int i = 0; i < pt->count; i++) {
        printf("%d ", current->data);
        if (current != pt->last)
            current = current->next;
    }
    puts("");
    /* Тест функции ddlist_is_empty */
    printf("%d\n", ddlist_is_empty(pt));
    /* Тест функции ddlist_insert */
    ddlist_insert(pt, new_ddlist_node(1001, NULL, NULL), 1);
    current = pt->first;
    for (int i = 0; i < pt->count; i++) {
        printf("%d ", current->data);
        if (current != pt->last)
            current = current->next;
    }
    puts("");
    /* Тест функции ddlist_remove */
    free(ddlist_remove(pt, 1));
    current = pt->first;
    for (int i = 0; i < pt->count; i++) {
        printf("%d ", current->data);
        if (current != pt->last)
            current = current->next;
    }
    puts("");
    /* Тест функции ddlist_find */
    printf("%d\n", ddlist_find(pt, 1001));
    printf("%d\n", ddlist_find(pt, 100));
}