#include <iostream>
#include <windows.h>
#include "list.h"

int* m_original = nullptr, * m_copy = nullptr;
int c = 0, p = 0, n;

using namespace std;

int* CreateMassive()
{
	cout << "Введите размер массива: " << endl;
	n; cin >> n;
	cout << "Как будет происходить генерация с повтором | без повтором  [1 | 0]: " << endl;
	bool repeat; cin >> repeat;
	m_original = new int[n];

	if (repeat)
	{
		for (int i = 0; i < n; i++)
			m_original[i] = rand() % n;
		return m_original;
	}
	else
	{
		bool *used = new bool[n];
		for (int i = 0; i < n; i++)		
			used[i] = false;

		int count = 0;
		while (count < n)
		{
			int num = rand() % n;
			if (!used[num])
			{
				m_original[count] = num;
				used[num] = true;
				count++;
			}
		}
		delete[] used;
		return m_original;
	}
}

void Show(int m[])
{
	cout << "Исходный массив: " << endl;
	for (int i = 0; i < n; i++)
		cout << "[" << m_original[i] << "] ";
	cout << endl << endl;
	cout << "Отсортированный массив: " << endl;
	for (int i = 0; i < n; i++)
		cout << "[" << m[i] << "] ";

	cout << endl;
}

void Show(List* list)
{
	cout << "Исходный массив: " << endl;
	for (int i = 0; i < n; i++)
		cout << "[" << m_original[i] << "] ";
	cout << endl << endl;
	cout << "Отсортированный массив: " << endl;
	for (int i = 0; i < n; i++)
	{
		List* current = list[i].next;
		while (current != nullptr)
		{
			cout << "[" << current->data << "] ";
			current = current->next;
		}
	}
	cout << endl;
}

void KarmanWithAdditionalMassive() // Простейшая карманная сортировка
{
	for (int i = 0; i < n; i++)
		m_copy[i] = m_original[i];
	int* sort = new int[n];
	for (int i = 0; i < n; i++, p++)
		sort[m_copy[i]] = m_copy[i];
	Show(sort);
	cout << "Количество перестановок: " << p << endl;
	cout << "Количество сравнений: " << c << endl;
	c = 0; p = 0;
	delete[] sort;
}

void KarmanWithoutAdditionalMassive() // Простейшая карманная сортировка
{
	for (int i = 0; i < n; i++)
		m_copy[i] = m_original[i];

	for (int i = 0; i < n; i++)
		while (++c && m_copy[i] != i)
		{
			int temp = m_copy[i];
			m_copy[i] = m_copy[temp];
			m_copy[temp] = temp;
			p++;
		}
	Show(m_copy);
	cout << "Количество перестановок: " << p << endl;
	cout << "Количество сравнений: " << c << endl;
	c = 0; p = 0;
}

void KarmanSelect() 
{
	cout << "Выберите, как будет происходить простейшая карманная сортировка: " << endl;
	cout << "1) С помощью вспомогательного массива " << endl;
	cout << "2) Без помощи вспомогательного массива " << endl;
	int choice; cin >> choice;
	switch (choice) {
		case 1:
		{
			KarmanWithAdditionalMassive();
			break;
		}

		case 2: 
		{
			KarmanWithoutAdditionalMassive();
			break;
		}
	}
}

void GenericKarmanSort() // Обобщенная карманная сортировка
{
	List* sort = new List[n];

	for (int i = 0; i < n; i++)
		m_copy[i] = m_original[i];

	for (int i = 0; i < n; i++)
		sort[i].next = NULL;

	for (int i = 0; i < n; i++, p++)
		Push(&sort[m_copy[i]], m_copy[i]);

	Show(sort);
	cout << "Количество пересылок: " << p << endl; // Проверить в методичке 
	cout << "Количество сравнений: " << c << endl;
	c = 0; p = 0;
	for (int i = 0; i < n; i++)
		Clear(sort[i].next);
	delete[] sort;
}

void RadixSort() // Поразрядная карманная сортировка
{
	List* sort = new List[10];

	for (int i = 0; i < n; i++)
		m_copy[i] = m_original[i];

	int k = n - 1;
	int i = 0;
	while (k >= 1)
	{
		i++;
		k /= 10;
		for (int j = 0; j < 10; j++)
			sort[j].next = NULL;
		for (int j = 0; j < n; j++)
		{
			int div = 1;
			for (int l = 0; l < i; l++, div *= 10);
			Push(&sort[((m_copy[j] % div) * 10) / div], m_copy[j]);
			p++;
		}
		for (int j = 0, l = 0; l < n; j++)
		{
			List* temp = sort[j].next;
			while (temp != NULL)
			{
				m_copy[l] = temp->data;
				temp = temp->next;
				l++;
				p++;
			}
		}
		for (int j = 0; j < 10; j++)
			Clear(sort[j].next);
	}
	Show(m_copy);
	cout << "Количество пересылок: " << p << endl; 
	cout << "Количество сравнений: " << c << endl;
	c = 0; p = 0;
	delete[] sort;
}


void Dialog()
{
	int var;
	while (true) {
		cout << "1) Создать массив." << endl;
		cout << "2) Вывести исходный массив." << endl;
		cout << "3) Простейшая карманная сортировка" << endl;
		cout << "4) Обобщенная карманная сортировка" << endl;
		cout << "5) Поразрядная сортировка" << endl;
		cout << "Введите, пожалуйста, номер необходимого действия:" << endl;
		cin >> var;
		cout << "______________________________________________________" << endl << endl;
		switch (var) {
			case 1:
			{
				if (m_original != nullptr)
				{
					delete[] m_original;
					delete[] m_copy;
				}
				m_original = CreateMassive();
				m_copy = new int[n];
				break;
			}

			case 2:
			{
				if (m_original != nullptr)
				{
					for (int i = 0; i < n; i++)
						cout << "[" << m_original[i] << "] ";
					cout << endl;
				}
				else
				{
					cout << "Исходный массив не создан!" << endl;
				}
				break;
			}

			case 3: 
			{

				if (m_original != nullptr)
				{
					c = 0; p = 0;
					KarmanSelect();
				}
				else
				{
					cout << "Исходный массив не создан!" << endl;
				}
				break;
			}

			case 4:
			{

				if (m_original != nullptr)
				{
					c = 0; p = 0;
					GenericKarmanSort();
					
				}
				else
				{
					cout << "Исходный массив не создан!" << endl;
				}
				break;
			}

			case 5:
			{

				if (m_original != nullptr)
				{
					c = 0; p = 0;
					RadixSort();

				}
				else
				{
					cout << "Исходный массив не создан!" << endl;
				}
				break;
			}
		}
	}
}

int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	Dialog();
	delete[] m_original;
	delete[] m_copy;
}