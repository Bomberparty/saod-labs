#include <iostream>
#include <windows.h>
#include <string>
#include "list.h"

const int m = 10;

List list[m];

using namespace std;

int GetHash(string key)
{
	int sum = 0;
	for (int i = 0; i < key.length(); i++)
		sum += (int)key[i];
	return sum % m;
}

void Show()
{
	for (int i = 0; i < m; i++)
	{
		cout << "Ключ " << i + 1 << ": ";
		if (list[i].key != "")
			cout << list[i].key << " -> ";

		Node* tmp = list[i].head->next;
		while (tmp != nullptr)
		{
			cout << "[" << tmp->key << "] ";
			tmp = tmp->next;
		}
		cout << endl;
	}
	cout << endl;
}

int Search(string key, int& count)
{
	int f = -1;
	int hash = GetHash(key);
	if (++count && list[hash].key == key)
		f = hash;
	else
	{
		Node* tmp = list[hash].head->next;
		while (++count && tmp != nullptr)
		{
			if (tmp->key == key)
			{
				f = hash;
				break;
			}
			tmp = tmp->next;
		}
	}
	return f;
}

int Delete(string key)
{
	int f = 0;
	int hash = GetHash(key);
	if (list[hash].key == key)
	{
		if (list[hash].head->next == nullptr)
		{
			f = 1;
			list[hash].key = "";
		}
		else
		{
			list[hash].key = list[hash].head->next->key;
			Node* tmp = list[hash].head->next;
			list[hash].head->next = tmp->next;
			f = 1;
			delete tmp;
		}
	}
	else
	{
		Node* prev = list[hash].head;
		Node* tmp = list[hash].head->next;
		while (tmp != nullptr)
		{
			if (tmp->key == key)
			{
				prev->next = tmp->next;
				delete tmp;
				f = 1;
				break;
			}
			else
			{
				prev = tmp;
				tmp = tmp->next;
			}
		}
	}
	return f;
}

int Add(string key)
{
	int count = 0;
	int hash = GetHash(key);
	if (++count && list[hash].key.empty())
		list[hash].key = key;
	else
	{
		cout << endl << "Возникла конфликтная ситуация." << endl;
		Node* CurrentItem = Get(hash, count, list);
		Node* tmp = new Node;
		tmp->key = key;
		tmp->next = nullptr;
		CurrentItem->next = tmp;
		CurrentItem = tmp;
	}
	return count;
}

void Dialog()
{
	int var, count = 0;
	while (true) {
		cout << "1) Добавить." << endl;
		cout << "2) Удалить." << endl;
		cout << "3) Произвести поиск." << endl;
		cout << "4) Отобразить таблицу." << endl;

		cin >> var;
		cout << "______________________________________________________" << endl << endl;
		switch (var) {
			case 1:
			{
				cout <<  "Введите ключ: ";
				string key; cin >> key;
				count = 0;
				if (Search(key, count) != -1)
					cout <<  "Ключ уже был использован. Количество сравнений: " << count << endl;
				else
				{
					count = Add(key);
					cout << "Новый ключ успешно добавлен. Количество сравнений: " << count << endl;
				}
				break;
			}

			case 2:
			{
				cout <<  "Введите ключ: ";
				string key; cin >> key;
				if (Delete(key) == 1)
					cout << "Значение успешно удалено." << endl;
				else
					cout <<  "Ключ не найден!" << endl;
				break;
			}

			case 3:
			{
				cout << endl << "Введите ключ: ";
				string key; cin >> key;
				count = 0;
				if (Search(key, count) != -1)
					cout << "Успешно найдено. Ключ: " << Search(key, count) + 1 << ". Количество сравнений: " << count << endl;
				else
					cout << "Ключ не найден!" << endl;
				break;
			}

			case 4:
			{
				Show();
				break;
			}
		}
	}
}

int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	for (int i = 0; i < m; i++)
	{
		list[i].key = "";
		list[i].head = new Node;
		list[i].head->next = nullptr;
	}
	Dialog();
}
