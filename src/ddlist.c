#include "ddlist.h"

struct ddlist* new_ddlist()
{
    struct ddlist* pt = (struct ddlist*)malloc(sizeof(struct ddlist));
    pt->first = NULL;
    pt->last = NULL;
    pt->count = 0;
    return pt;
}

int ddlist_is_empty(struct ddlist* pt)
{
    return pt->count == 0;
}