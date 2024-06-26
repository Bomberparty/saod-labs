#ifndef __MYHASHTABLE_H__
#define __MYHASHTABLE_H__

#include "typedefs.h"
#include "myList.h"
#include <stdlib.h>

typedef struct ht_cell_tag {
    u8* data;
    myList* conflicts;
} htCell;

typedef struct my_hashtable_struct {
    htCell* items;
    u32 size;
    u32 count;
} myHashtable;

myHashtable* new_myHashtable(u32 size);

_Bool myHashtable_is_full(myHashtable* self);

u64 myHashtable_hash(myHashtable* self, u8* key);

_Bool myHashtable_find(myHashtable* self, u8* key, i32* cmp);

_Bool myHashtable_set(myHashtable* self, u8* key, i32* cmp);

_Bool myHashtable_remove(myHashtable* self, u8* key);

void delete_myHashtable(myHashtable* self);
#endif