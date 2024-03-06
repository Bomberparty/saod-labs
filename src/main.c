// #include "sdlist_dialog.h"
#include "sdlist.c"
#include "sdlist_dialog.c"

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
    dialog_mainloop;
    return 0;
}