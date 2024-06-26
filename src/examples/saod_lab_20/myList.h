#ifndef __MYLIST_H__
#define __MYLIST_H__

#include "typedefs.h"

#define c_counter$(x) if (x != NULL) (*x)++

typedef struct my_node {
    u8* data;
    struct my_node* next;
} myNode;

typedef struct my_list {
    myNode* first;
    myNode* last;
} myList;

myNode* new_myNode(u8* data, myNode* next);

myList* new_myList();

_Bool myList_is_empty(myList* self);

void myList_append(myList* self, myNode* data);

myNode* myList_find(myList* self, u8* query, i32* cmp);

_Bool myList_remove(myList* self, myNode * data);

myNode* myList_pop_first(myList* self);

void delete_myList(myList* self);

#endif