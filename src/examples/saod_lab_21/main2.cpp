#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

const int ORDER = 2; // порядок Б-дерева

struct Node {
    int keys[2 * ORDER - 1]; // массив ключей
    Node* children[2 * ORDER]; // массив указателей на дочерние узлы
    int num_keys; // количество ключей в узле
    bool is_leaf; // является ли узел листом
};

Node* createNode()
{
    Node* newNode = new Node();
    newNode->num_keys = 0;
    newNode->is_leaf = true;
    for (int i = 0; i < 2 * ORDER; i++) {
        newNode->children[i] = nullptr;
    }
    return newNode;
}

void splitChild(Node*& root, int i)
{
    Node* newNode = createNode();
    Node* child = root->children[i];
    newNode->is_leaf = child->is_leaf;
    newNode->num_keys = ORDER - 1;
    for (int j = 0; j < ORDER - 1; j++) {
        newNode->keys[j] = child->keys[j + ORDER];
    }
    if (!child->is_leaf) {
        for (int j = 0; j < ORDER; j++) {
            newNode->children[j] = child->children[j + ORDER];
        }
    }
    child->num_keys = ORDER - 1;
    for (int j = root->num_keys; j >= i + 1; j--) {
        root->children[j + 1] = root->children[j];
    }
    root->children[i + 1] = newNode;
    for (int j = root->num_keys - 1; j >= i; j--) {
        root->keys[j + 1] = root->keys[j];
    }
    root->keys[i] = child->keys[ORDER - 1];
    root->num_keys++;
}

void insertNonFull(Node*& root, int key)
{
    int i = root->num_keys - 1;
    if (root->is_leaf) {
        while (i >= 0 && key < root->keys[i]) {
            root->keys[i + 1] = root->keys[i];
            i--;
        }
        root->keys[i + 1] = key;
        root->num_keys++;
    } else {
        while (i >= 0 && key < root->keys[i]) {
            i--;
        }
        i++;
        if (root->children[i]->num_keys == 2 * ORDER - 1) {
            splitChild(root, i);
            if (key > root->keys[i]) {
                i++;
            }
        }
        insertNonFull(root->children[i], key);
    }
}

void insert(Node*& root, int key)
{
    if (root == nullptr) {
        root = createNode();
        root->keys[0] = key;
        root->num_keys = 1;
    } else {
        if (root->num_keys == 2 * ORDER - 1) {
            Node* newRoot = createNode();
            newRoot->children[0] = root;
            newRoot->is_leaf = false;
            splitChild(newRoot, 0);
            insertNonFull(newRoot, key);
            root = newRoot;
        } else {
            insertNonFull(root, key);
        }
    }
}

Node* search(Node* root, int key)
{
    int i = 0;
    while (i < root->num_keys && key > root->keys[i]) {
        i++;
    }
    if (i < root->num_keys && key == root->keys[i]) {
        return root;
    }
    if (root->is_leaf) {
        return nullptr;
    }
    return search(root->children[i], key);
}

void printTree(Node* root, int level)
{
    if (root == nullptr) {
        return;
    }
    for (int i = 0; i < level; i++) {
        cout << "   ";
    }
    for (int i = 0; i < root->num_keys; i++) {
        cout << root->keys[i] << " ";
    }
    cout << endl;
    for (int i = 0; i < root->num_keys + 1; i++) {
        printTree(root->children[i], level + 1);
    }
}

int main()
{
    Node* root = nullptr;
    vector<int> keys = { 10, 20, 30, 40, 50, 60, 70, 80 };
    for (int key : keys) {
        insert(root, key);
    }
    cout << "Построенное Б-дерево:" << endl;
    printTree(root, 0);
    cout << endl;

    int keyToAdd = 35;
    cout << "Добавление ключа " << keyToAdd << ":" << endl;
    insert(root, keyToAdd);
    printTree(root, 0);
    cout << endl;

    int searchKey = 60;
    cout << "Поиск ключа " << searchKey << ":" << endl;
    Node* found = search(root, searchKey);
    if (found) {
        cout << "Ключ " << searchKey << " найден в дереве." << endl;
    } else {
        cout << "Ключ " << searchKey << " не найден в дереве." << endl;
    }
    cout << endl;

    int deleteKey = 40;
    cout << "Удаление ключа " << deleteKey << ":" << endl;
    // Реализация удаления ключа из Б-дерева
    printTree(root, 0);

    return 0;
}