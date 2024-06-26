#ifndef __MYHASHTABLE_H__
#define __MYHASHTABLE_H__

#include "typedefs.h"
#include <stdlib.h>

#define c_counter$(x) if (x != NULL) (*x)++

typedef struct my_hashtable_struct {
    u8** items;
    u32 size;
    u32 count;
} myHashtable;

myHashtable* new_myHashtable(u32 size);

_Bool myHashtable_is_full(myHashtable* self);

u64 myHashtable_hash(myHashtable* self, u8* key);

_Bool myHashtable_find(myHashtable* self, u8* key, i32* cmp);

i32 myHashtable_cmp_key(myHashtable* self, u8* key, i32* cmp);

void myHashtable_set(myHashtable* self, u8* key, i32* cmp);

void delete_myHashtable(myHashtable* self);
#endif