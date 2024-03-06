#include "dstack_dialog.h"

#ifdef DSTACK_DIALOG_H
#define dialog_mainloop dstack_dialog_mainloop()
#endif

int main()
{
    dialog_mainloop;
    return 0;
}