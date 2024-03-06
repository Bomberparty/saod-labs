#include "squeue_dialog.h"

#ifdef DSTACK_DIALOG_H
#define dialog_mainloop dstack_dialog_mainloop()
#endif
#ifdef SQUEUE_DIALOG_H
#define dialog_mainloop squeue_dialog_mainloop()
#endif

int main()
{
    dialog_mainloop;
    return 0;
}