#include "myHashtable.h"
#include <string.h>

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

_Bool myHashtable_is_full(myHashtable* self)
{
    return (self->count == self->size);
}

_Bool myHashtable_is_empty(myHashtable* self)
{
    return (self->count == 0);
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

_Bool myHashtable_find(myHashtable* self, u8* key, i32* cmp)
{
    u64 hash = myHashtable_hash(self, key);
    if (self->items[hash] != NULL) {
        if (strcmp(self->items[hash], key) == 0) {
            c_counter$(cmp);
            return 1;
        } else {
            for (i32 i = 1; i < self->size; i++) {
                c_counter$(cmp);
                if (strcmp(self->items[(hash + i) % self->size], key) == 0)
                    return 1;
            }
        }
    }
    return 0;
}

i32 myHashtable_cmp_key(myHashtable* self, u8* key, i32* cmp)
{
    u64 hash = myHashtable_hash(self, key);
    if (self->items[hash] != NULL) {
        if (strcmp(self->items[hash], key) == 0) {
            c_counter$(cmp);
            return hash;
        } else {
            for (i32 i = 1; i < self->size; i++) {
                c_counter$(cmp);
                if (self->items[(hash + i) % self->size] != NULL) {
                    if (strcmp(self->items[(hash + i) % self->size], key) == 0)
                        return (hash + i) % self->size;
                }
            }
        }
    }
    return -1;
}

void myHashtable_set(myHashtable* self, u8* key, i32* cmp)
{
    if (myHashtable_is_full(self) || myHashtable_cmp_key(self, key, NULL) >= 0)
        return;
    u64 hash = myHashtable_hash(self, key);
    if (self->items[myHashtable_hash(self, key)] != NULL) {
        for (i32 i = 1; i < self->size; i++) {
            c_counter$(cmp);
            if (self->items[(hash + i) % self->size] == NULL) {
                self->items[(hash + i) % self->size] = key;
                self->count++;
                return;
            }
        }
    }
    c_counter$(cmp);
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