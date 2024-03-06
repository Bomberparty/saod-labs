#include "slist_dialog.h"

/* Юзер дефайны для первой лабы */
#ifdef DSTACK_DIALOG_H
#define dialog_mainloop dstack_dialog_mainloop()
#endif
/* Юзер дефайны для второй лабы */
#ifdef SQUEUE_DIALOG_H
#define dialog_mainloop squeue_dialog_mainloop()
#endif
/* Юзер дефайны для третьей лабы */
#ifdef DQUEUE_DIALOG_H
#define dialog_mainloop dqueue_dialog_mainloop()
#endif
/* Юзер дефайны для четвертой лабы */
#ifdef SLIST_DIALOG_H
#define dialog_mainloop slist_dialog_mainloop()
#endif

int main()
{
    dialog_mainloop;
    return 0;
}