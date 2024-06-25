#include "myHashtable.h"

myHashtable* new_myHashtable(u32 size)
{
    myHashtable* self = (myHashtable*)malloc(sizeof(myHashtable));
    self->items = (u8**)malloc(sizeof(u8*) * size);
    for (i32 i = 0; i < size; i++)
        self->items[i] = NULL;
    self->size = size;
    self->count = 0;
    return self;
}

u64 myHashtable_hash(myHashtable* self, u8* key)
{
    u64 res = 0;
    u32 i = 0;
    u8 char_buff = 0;
    while (key[i] != 0) {
        char_buff = key[i];
        res += char_buff;
        i++;
    }
    return res % (self->size);
}

_Bool myHashtable_find(myHashtable* self, u8* key)
{
    return (self->items[myHashtable_hash(self, key)] != 0);
}

void myHashtable_set(myHashtable* self, u8* key)
{
    self->items[myHashtable_hash(self, key)] = key;
    self->count++;
}

void delete_myHashtable(myHashtable* self)
{
    for (i32 i = 0; i < self->size; i++)
        free(self->items[i]);
    free(self->items);
    free(self);
    self = NULL;
}