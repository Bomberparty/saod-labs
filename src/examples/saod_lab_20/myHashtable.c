#include "myHashtable.h"
#include <stdio.h>
#include <string.h>

myHashtable* new_myHashtable(u32 size)
{
    myHashtable* self = (myHashtable*)malloc(sizeof(myHashtable));
    self->items = (htCell*)malloc(sizeof(htCell) * size);
    for (i32 i = 0; i < size; i++) {
        self->items[i].data = NULL;
        self->items[i].conflicts = NULL;
    }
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
    if (self->items[hash].data == NULL) {
        c_counter$(cmp);
        return 0;
    }
    if (strcmp(self->items[hash].data, key) == 0) {
        c_counter$(cmp);
        return 1;
    }
    if (self->items[hash].conflicts != NULL) {
        myNode* res = myList_find(self->items[hash].conflicts, key, cmp);
        if (res != NULL)
            return (strcmp(res->data, key) == 0);
    }
    return 0;
}

/**
 * @brief Returns True if the element is set.
 * Otherwise returns False
 *
 * @param self
 * @param key
 * @param cmp
 * @return _Bool
 */
_Bool myHashtable_set(myHashtable* self, u8* key, i32* cmp)
{
    u64 hash = myHashtable_hash(self, key);
    if (self->items[hash].data == NULL) {
        c_counter$(cmp);
        self->items[hash].data = key;
        self->count++;
        return 1;
    }
    if (strcmp(self->items[hash].data, key) == 0) {
        c_counter$(cmp);
        return 0;
    }
    if (self->items[hash].conflicts == NULL) {
        c_counter$(cmp);
        self->items[hash].conflicts = new_myList();
        myList_append(self->items[hash].conflicts, new_myNode(key, NULL));
        return 1;
    }
    if (myList_find(self->items[hash].conflicts, key, cmp)) {
        return 0;
    }
    c_counter$(cmp);
    myList_append(self->items[hash].conflicts, new_myNode(key, NULL));
    return 1;
}

/**
 * @brief Returns `True` if finds something to delete, otherwise `False`
 *
 * @param self
 * @param key
 * @return _Bool
 */
_Bool myHashtable_remove(myHashtable* self, u8* key)
{
    u64 hash = myHashtable_hash(self, key);
    if (self->items[hash].data == NULL) {
        return 0;
    }
    if (self->items[hash].conflicts == NULL) {
        free(self->items[hash].data);
        self->items[hash].data = NULL;
        return 1;
    }
    if (myList_is_empty(self->items[hash].conflicts)) {
        free(self->items[hash].data);
        self->items[hash].data = NULL;
        return 1;
    }
    if ((strcmp(self->items[hash].data, key) == 0) && !myList_is_empty(self->items[hash].conflicts)) {
        free(self->items[hash].data);
        myNode* rem = myList_pop_first(self->items[hash].conflicts);
        if (myList_is_empty(self->items[hash].conflicts)) {
            delete_myList(self->items[hash].conflicts);
            self->items[hash].conflicts = NULL;
        }
        self->items[hash].data = rem->data;
        free(rem);
        return 1;
    }
    myNode* rem = myList_find(self->items[hash].conflicts, key, NULL);
    if (rem == self->items[hash].conflicts->first) {
        myList_pop_first(self->items[hash].conflicts);
        if (myList_is_empty(self->items[hash].conflicts)) {
            delete_myList(self->items[hash].conflicts);
            self->items[hash].conflicts = NULL;
        }
        return 1;
    }
    _Bool res = myList_remove(self->items[hash].conflicts, rem);
    if (myList_is_empty(self->items[hash].conflicts)) {
        delete_myList(self->items[hash].conflicts);
        self->items[hash].conflicts = NULL;
    }
    return res;
}

void delete_myHashtable(myHashtable* self)
{
    for (i32 i = 0; i < self->size; i++) {
        delete_myList(self->items[i].conflicts);
        free(self->items[i].data);
    }
    free(self->items);
    free(self);
    self = NULL;
}