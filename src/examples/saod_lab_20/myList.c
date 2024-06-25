#include "myList.h"
#include <stdlib.h>
#include <string.h>

myNode* new_myNode(u8* data, myNode* next)
{
    myNode* ptr = (myNode*)malloc(sizeof(myNode));
    ptr->data = data;
    ptr->next = next;
    return ptr;
}

myList* new_myList()
{
    myList* ptr = (myList*)malloc(sizeof(myList));
    ptr->first = NULL;
    ptr->last = NULL;
    return ptr;
}

_Bool myList_is_empty(myList* self)
{
    return (self->first == NULL) && (self->last == NULL);
}

void myList_append(myList* self, myNode* data)
{
    if (myList_is_empty(self)) {
        self->first = data;
        self->last = data;
        return;
    }
    myNode* p_last = self->last;
    p_last->next = data;
    self->last = data;
}

myNode* myList_find(myList* self, u8* query, i32* cmp)
{
    myNode* current = self->first;
    while (current != NULL) {
        (*cmp)++;
        if (strcmp(current->data, query) == 0)
            return current;
        current = current->next;
    }
    return NULL;
}

void myList_remove(myList* self, myNode* data)
{
    myNode* current = self->first;
    while (current != NULL && current->next != data)
        current = current->next;
    current->next = data->next;
    free(data);
    data = NULL;
}

myNode* myList_pop_first(myList* self)
{
    if (myList_is_empty(self))
        return NULL;
    myNode* res = self->first;
    if (self->first == self->last) {
        self->first = NULL;
        self->last = NULL;
    } else {
        self->first = res->next;
    }
    return res;
}