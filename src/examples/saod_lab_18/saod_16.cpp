#include <iostream>
// #include <windows.h>
#include <string>

const int n = 10;

using namespace std;

int GetHash(string key, int n)
{
    int sum = 0;
    for (int i = 0; i < key.length(); i++)
        sum += (int)key[i];
    return sum % n; // % n
}

void ProcessHash(string key, int n)
{
    int sum = 0;

    for (int i = 0; i < key.length(); i++) {
        cout << "'" << key[i] << "'";
        sum += int(key[i]);

        if (i < key.length() - 1)
            cout << " + ";
    }

    cout << " = ";

    for (int i = 0; i < key.length(); i++) {
        cout << int(key[i]);

        if (i < key.length() - 1)
            cout << " + ";
        else
            cout << " = (" << sum << " % 10 ~= " << sum % n << ")";
    }
}

int Search(string key, string* Table, int n)
{
    if (Table[GetHash(key, n)] == key)
        return GetHash(key, n);
    else
        return -1;
}

void Show(string* Table, int n)
{
    for (int i = 0; i < n; i++)
        cout << "Ключ " << i + 1 << ": " << Table[i] << endl;
}

string* Create(int n)
{
    string* Table = new string[n];
    for (int i = 0; i < n; i++)
        Table[i] = "";

    for (int i = 0; i < n; i++) {
        string key;

        cout << "Введите " << i + 1 << "-ый ключ: ";
        cin >> key;

        if (Table[GetHash(key, n)] == "")
            Table[GetHash(key, n)] = key;
        else {

            cout << "Конфликт с ключом '" << Table[GetHash(key, n)] << "', попробуйте заменить ключ." << endl;
            ProcessHash(Table[GetHash(key, n)], n);
            cout << endl;
            ProcessHash(key, n);
            cout << endl;
            i--;
            continue;
        }
    }
    return Table;
}

void Dialog(string* hashTable)
{
    int var;
    while (true) {
        cout << "\t1. Создать таблицу." << endl;
        cout << "\t2. Произвести поиск." << endl;
        cout << "\t3. Отобразить таблицу." << endl;
        cout << "Выберите предпочитаемую опцию: ";
        cin >> var;
        cout << "______________________________________________________" << endl
             << endl;
        switch (var) {
        case 1: {
            if (hashTable != nullptr) {
                delete[] hashTable;
            }
            hashTable = Create(n);
            cout << "Таблица успешно создана!" << endl;
            break;
        }

        case 2: {
            if (hashTable != nullptr) {
                cout << "Введите значение ключа = ";
                string key;
                cin >> key;
                if (Search(key, hashTable, n) != -1)
                    cout << "Ключ = " << Search(key, hashTable, n) + 1 << endl;
                else
                    cout << "Не найдено!" << endl;
            } else
                cout << "Таблица не инициализирована!" << endl;
            break;
        }

        case 3: {
            if (hashTable != nullptr)
                Show(hashTable, n);
            else
                cout << "Таблица не инициализирована!" << endl;
            break;
        }
        }
    }
}

int main()
{
    string* hashTable = nullptr;
    Dialog(hashTable);
}
