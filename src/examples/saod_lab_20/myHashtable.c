#include "myHashtable.h"
#include <string.h>

myHashtable* new_myHashtable(u32 size)
{
    myHashtable* self = (myHashtable*)malloc(sizeof(myHashtable));
    self->items = (myList**)malloc(sizeof(myList*) * size);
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
    if (self->items[hash] != NULL)
        return (myList_find(self->items[hash], key, cmp) != NULL);
    return 0;
}

void myHashtable_set(myHashtable* self, u8* key, i32* cmp)
{
    u64 hash = myHashtable_hash(self, key);
    if (self->items[hash] != NULL) {
        if (myList_find(self->items[hash], key, cmp) != NULL)
            return;
        myList_append(self->items[hash], new_myNode(key, NULL));
        return;
    }
    (*cmp)++;
    self->items[hash] = new_myList();
    myList_append(self->items[hash], new_myNode(key, NULL));
    self->count++;
}

void myHashtable_remove(myHashtable* self, u8* key)
{
    u64 hash = myHashtable_hash(self, key);
    if (self->items[hash] == NULL)
        return;
    i32 cmp = 0;
    myNode* rem = myList_find(self->items[hash], key, &cmp);
    if (rem == NULL)
        return;
    if (rem == self->items[hash]->first) {
        myList_pop_first(self->items[hash]);
    } else {
        myList_remove(self->items[hash], rem);
    }
    if (myList_is_empty(self->items[hash])) {
        free(self->items[hash]);
        self->items[hash] = NULL;
    }
}

void delete_myHashtable(myHashtable* self)
{
    for (i32 i = 0; i < self->size; i++)
        free(self->items[i]);
    free(self->items);
    free(self);
    self = NULL;
}