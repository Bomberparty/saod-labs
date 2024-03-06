<<<<<<< HEAD
// #include "dlist.c"
#include "dlist.h"
=======
#include "sdlist_dialog.h"
>>>>>>> d9b0e57 (Удалил ненужный комментарий в main)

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

int main()
{
    // dialog_mainloop;
    struct dlist* pt = new_dlist();
    /* Тест функции dlist_is_empty */
    printf("%d\n", dlist_is_empty(pt));
    /* Тест функции dlist_push */
    struct dlist_node* data = (struct dlist_node*)malloc(sizeof(struct dlist_node));
    data->data = 228;
    data->next = NULL;
    dlist_push(pt, data);
    struct dlist_node* data2 = (struct dlist_node*)malloc(sizeof(struct dlist_node));
    data2->data = 2128;
    data2->next = NULL;
    dlist_push(pt, data2);
    struct dlist_node* data3 = (struct dlist_node*)malloc(sizeof(struct dlist_node));
    data3->data = 1337;
    data3->next = NULL;
    dlist_push(pt, data3);
    struct dlist_node* current = pt->first;
    while (current != pt->last->next) {
        printf(" %d ", current->data);
        current = current->next;
    }
    puts("");
    /* Тест функции dlist_remove*/
    dlist_remove(pt, 1);
    current = pt->first;
    while (current != pt->last->next) {
        printf(" %d ", current->data);
        current = current->next;
    }
    puts("");
    /* Тест функции dlist_find */
    printf("%d\n", dlist_find(pt, 228));
    /* Тест функции dlist_insert*/
    struct dlist_node* data4 = (struct dlist_node*)malloc(sizeof(struct dlist_node));
    data4->data = 1337;
    data4->next = NULL;
    dlist_insert(pt, data4, 1);
    current = pt->first;
    while (current != pt->last->next) {
        printf(" %d ", current->data);
        current = current->next;
    }
    puts("");
    return 0;
}