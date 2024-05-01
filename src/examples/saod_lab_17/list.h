#pragma once

#include <iostream>

struct List
{
	int data;
	List* next;
};

void Push(List* list, int data)
{
	while (list->next != nullptr)
		list = list->next;
	list->next = new List;
	list->next->data = data;
	list->next->next = nullptr;
}

void Clear(List* head)
{
	while (head != nullptr)
	{
		List* temp = head;
		head = head->next;
		delete temp;
	}
}