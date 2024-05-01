#pragma once

#include <iostream>
#include <string>

using namespace std;

struct Node
{
	string key;
	Node* next;
};

struct List
{
	string key;
	Node* head;
};

Node* Get(int index, int& count, List *list)
{
	Node* current = list[index].head;
	while (++count && current->next != nullptr)
		current = current->next;
	return current;
}