#include <cstdlib>
#include <iostream>

using namespace std;

struct TreeNode {
    int* keys;
    int t, n;
    bool leaf;
    TreeNode** C;

public:
    TreeNode(int temp, bool bool_leaf);
    void insertNonFull(int k);
    void splitChild(int i, TreeNode* y);
    void output(int level);
    TreeNode* search(int k);
    int getPredecessor(int idx);
    int getSuccessor(int idx);
    int findKeyIdx(int k);
    void removeFromLeaf(int idx);
    void removeFromNonLeaf(int idx);
    void fill(int idx);
    void borrowFromPrev(int idx);
    void borrowFromNext(int idx);
    void rebalanceNodes(int idx, TreeNode* sibling);
    void insertNonFullWithRebalance(int k);
    void merge(int idx);
    void remove(int k);
};

struct BTree {
    TreeNode* root;
    int t;

public:
    BTree(int temp)
    {
        root = NULL;
        t = temp;
    }

    void output()
    {
        if (root != NULL)
            root->output(0);
    }

    TreeNode* search(int k)
    {
        return (root == NULL) ? NULL : root->search(k);
    }

    void insert(int k);
    void remove(int k);
};

BTree* tree(nullptr);

TreeNode::TreeNode(int t, bool leaf)
{
    this->t = t;
    this->leaf = leaf;

    keys = new int[2 * t - 1];
    C = new TreeNode*[2 * t];

    n = 0;
}

int TreeNode::getPredecessor(int idx)
{
    TreeNode* current = C[idx];
    while (!current->leaf) {
        current = current->C[current->n];
    }
    int predecessor = current->keys[current->n - 1];
    cout << "Замещающая: " << predecessor << endl; // Вывод предшественника
    return predecessor;
}

int TreeNode::getSuccessor(int idx)
{
    TreeNode* current = C[idx + 1];
    while (!current->leaf) {
        current = current->C[0];
    }
    int successor = current->keys[0];
    cout << "Замещающая: " << successor << endl; // Вывод следующего ключа
    return successor;
}

int TreeNode::findKeyIdx(int k)
{
    int idx = 0;
    while (idx < n && keys[idx] < k)
        idx++;
    return idx;
}

void TreeNode::remove(int k)
{
    int idx = findKeyIdx(k);

    if (idx < n && keys[idx] == k && leaf) {
        removeFromLeaf(idx);
    } else if (idx < n && keys[idx] == k) {
        removeFromNonLeaf(idx);
    } else {
        if (leaf) {
            cout << "Ключ " << k << " НЕ найден в дереве!" << endl;
            return;
        }

        bool isLastKey = (idx == n);

        if (C[idx]->n < t) {
            fill(idx);
        }

        if (isLastKey && idx > n)
            C[idx - 1]->remove(k);
        else
            C[idx]->remove(k);
    }
}

void TreeNode::removeFromLeaf(int idx)
{
    for (int i = idx + 1; i < n; i++)
        keys[i - 1] = keys[i];
    n--;
}

void TreeNode::removeFromNonLeaf(int idx)
{
    int k = keys[idx];

    if (C[idx]->n >= t) {
        int predecessor = getPredecessor(idx);
        keys[idx] = predecessor;
        C[idx]->remove(predecessor);
    } else if (C[idx + 1]->n >= t) {
        int successor = getSuccessor(idx);
        keys[idx] = successor;
        C[idx + 1]->remove(successor);
    } else {
        merge(idx);
        C[idx]->remove(k);
    }
}

void TreeNode::fill(int idx)
{
    if (idx != 0 && C[idx - 1]->n >= t)
        borrowFromPrev(idx);
    else if (idx != n && C[idx + 1]->n >= t)
        borrowFromNext(idx);
    else {
        // Недостаточно ключей для удаления
        if (idx != n)
            merge(idx);
        else
            merge(idx - 1);
    }
}

void TreeNode::borrowFromPrev(int idx)
{
    TreeNode* child = C[idx];
    TreeNode* sibling = C[idx - 1];

    for (int i = child->n - 1; i >= 0; i--)
        child->keys[i + 1] = child->keys[i];

    if (!child->leaf) {
        for (int i = child->n; i >= 0; i--)
            child->C[i + 1] = child->C[i];
    }

    child->keys[0] = keys[idx - 1];

    if (!leaf)
        child->C[0] = sibling->C[sibling->n];

    keys[idx - 1] = sibling->keys[sibling->n - 1];

    // cout << "sibling->keys[sibling->n - 1]" << keys[idx - 1];

    child->n++;
    sibling->n--;
}

void TreeNode::borrowFromNext(int idx)
{
    TreeNode* child = C[idx];
    TreeNode* sibling = C[idx + 1];

    child->keys[child->n] = keys[idx];

    if (!child->leaf)
        child->C[child->n + 1] = sibling->C[0];

    keys[idx] = sibling->keys[0]; // Корень

    // cout << "sibling->keys[0]" << keys[idx];

    for (int i = 1; i < sibling->n; i++)
        sibling->keys[i - 1] = sibling->keys[i];

    if (!sibling->leaf) {
        for (int i = 1; i <= sibling->n; i++)
            sibling->C[i - 1] = sibling->C[i];
    }

    child->n++;
    sibling->n--;
}

void TreeNode::merge(int idx)
{
    TreeNode* child = C[idx];
    TreeNode* sibling = C[idx + 1];

    child->keys[t - 1] = keys[idx]; // текущий узел + следующий соседний узел
    // cout << "После объединения узлов замещающей вершиной становится " << keys[idx] << endl;

    for (int i = 0; i < sibling->n; i++)
        child->keys[i + t] = sibling->keys[i];

    if (!child->leaf) {
        for (int i = 0; i <= sibling->n; i++)
            child->C[i + t] = sibling->C[i];
    }

    for (int i = idx + 1; i < n; i++)
        keys[i - 1] = keys[i];

    for (int i = idx + 2; i <= n; i++)
        C[i - 1] = C[i];

    child->n += sibling->n + 1;
    n--;

    delete sibling;
}

void BTree::remove(int k)
{
    if (!root) {
        cout << "Дерево пусто!" << endl;
        return;
    }

    root->remove(k);

    if (root->n == 0) {
        TreeNode* tmp = root;

        if (root->leaf) {
            root = nullptr;
        } else {
            root = root->C[0];
        }
        delete tmp;
    }
}

void TreeNode::output(int level)
{
    for (int i = n - 1; i >= 0; i--) {
        if (!leaf && C[i + 1] != nullptr) {
            C[i + 1]->output(level + 1);
        }

        for (int j = 0; j < level; j++) {
            cout << "\t";
        }
        cout << keys[i] << endl;
    }

    if (!leaf && C[0] != nullptr) {
        C[0]->output(level + 1);
    }
}

TreeNode* TreeNode::search(int k)
{
    int i = 0;
    while (i < n && k > keys[i])
        i++;

    if (keys[i] == k)
        return this;

    if (leaf == true)
        return NULL;

    return C[i]->search(k);
}

void BTree::insert(int k)
{
    if (root == NULL) {
        root = new TreeNode(t, true);
        root->keys[0] = k;
        root->n = 1;
    } else {
        if (root->n == 2 * t - 1) {
            TreeNode* s = new TreeNode(t, false);
            s->C[0] = root;
            s->splitChild(0, root);

            int i = 0;
            if (s->keys[0] < k)
                i++;
            s->C[i]->insertNonFull(k);

            root = s;
        } else
            root->insertNonFull(k);
    }
}

void TreeNode::insertNonFull(int k)
{
    int i = n - 1;

    if (leaf == true) {
        while (i >= 0 && keys[i] > k) {
            keys[i + 1] = keys[i];
            i--;
        }

        keys[i + 1] = k;
        n = n + 1;
    } else {
        while (i >= 0 && keys[i] > k)
            i--;

        if (C[i + 1]->n == 2 * t - 1) {
            splitChild(i + 1, C[i + 1]);

            if (keys[i + 1] < k)
                i++;
        }
        C[i + 1]->insertNonFull(k);
    }
}

void TreeNode::splitChild(int i, TreeNode* y)
{
    TreeNode* z = new TreeNode(y->t, y->leaf);
    z->n = t - 1;

    for (int j = 0; j < t - 1; j++)
        z->keys[j] = y->keys[j + t];

    if (y->leaf == false) {
        for (int j = 0; j < t; j++)
            z->C[j] = y->C[j + t];
    }

    y->n = t - 1;

    for (int j = n, k = i + 1; j >= k + 1; j--)
        C[j + 1] = C[j];

    C[i + 1] = z;

    for (int j = n - 1; j >= i; j--)
        keys[j + 1] = keys[j];

    keys[i] = y->keys[t - 1];
    n = n + 1;
}

void Dialog()
{
    int var;
    while (true) {
        cout << "1) Построение дерева." << endl;
        cout << "2) Добавление новой вершины." << endl;
        cout << "3) Поиск заданной вершины." << endl;
        cout << "4) Удаление заданной вершины." << endl;
        cout << "5) Отображение дерева." << endl;
        cout << "Введите, пожалуйста, номер необходимого действия:" << endl;
        cin >> var;
        cout << "______________________________________________________" << endl
             << endl;
        switch (var) {
        case 1: {
            if (tree != nullptr)
                delete tree;
            cout << "Введите порядок дерева: " << endl;
            int v;
            cin >> v;
            tree = new BTree(v);
            break;
        }

        case 2: {
            if (tree != nullptr) {
                cout << "Введите информационную часть вершины: " << endl;
                int data;
                cin >> data;
                tree->insert(data);
            } else {
                cout << "Создайте хотя бы одну вершину!" << endl;
            }
            break;
        }

        case 3: {
            if (tree != nullptr) {
                cout << "Введите информационную часть вершины: " << endl;
                int data;
                cin >> data;
                {
                    (tree->search(data) != NULL) ? cout << endl
                                                        << data << " найдено!"
                                                 : cout << endl
                                                        << data << " не найдено!";
                }
                cout << endl;
            } else {
                cout << "Создайте хотя бы одну вершину!" << endl;
            }
            break;
        }

        case 4: {
            if (tree != nullptr) {
                cout << "Введите информационную часть вершины: " << endl;
                int data;
                cin >> data;
                tree->remove(data);

            } else {
                cout << "Создайте хотя бы одну вершину!" << endl;
            }
            break;
        }

        case 5: {
            if (tree != nullptr) {
                tree->output();
            } else {
                cout << "Создайте хотя бы одну вершину!" << endl;
            }
            break;
        }

        case 6: {
            if (tree != nullptr) {
                cout << "Введите количество вершин дерева: " << endl;
                int v;
                cin >> v;
                for (int i = 0; i < v; i++) {
                    tree->insert(rand() % v + 1);
                }
            }
            break;
        }
        }
    }
}

int main()
{
    // SetConsoleCP(1251);
    // SetConsoleOutputCP(1251);
    Dialog();
}