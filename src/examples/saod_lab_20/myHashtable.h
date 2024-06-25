#ifndef __MYHASHTABLE_H__
#define __MYHASHTABLE_H__

#include "typedefs.h"
#include "myList.h"
#include <stdlib.h>

typedef struct my_hashtable_struct {
    myList** items;
    u32 size;
    u32 count;
} myHashtable;

myHashtable* new_myHashtable(u32 size);

_Bool myHashtable_is_full(myHashtable* self);

u64 myHashtable_hash(myHashtable* self, u8* key);

_Bool myHashtable_find(myHashtable* self, u8* key, i32* cmp);

void myHashtable_set(myHashtable* self, u8* key, i32* cmp);

void myHashtable_remove(myHashtable* self, u8* key);

void delete_myHashtable(myHashtable* self);
#endif