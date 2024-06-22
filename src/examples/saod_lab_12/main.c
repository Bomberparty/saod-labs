#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct tree_node {
    int key;
    int count;
    struct tree_node* left;
    struct tree_node* right;
};

struct tree {
    struct tree_node* root;
};

struct tree* new_tree()
{
    struct tree* t = (struct tree*)malloc(sizeof(struct tree));
    t->root = NULL;
    return t;
}

struct tree_node* new_tree_node(int key)
{
    struct tree_node* node = (struct tree_node*)malloc(sizeof(struct tree_node));
    node->key = key;
    node->count = 1;
    node->left = NULL;
    node->right = NULL;
    return node;
}

int is_empty(struct tree* t)
{
    return t->root == NULL;
}

void tree_insert_recursive(struct tree* t, struct tree_node* node, int key)
{
    if (t->root == NULL) {
        t->root = new_tree_node(key);
        return;
    }
    if (node == NULL)
        node = t->root;
    if (node->key == key)
        node->count++;
    else if (node->key > key) {
        if (node->left == NULL) {
            node->left = new_tree_node(key);
        } else {
            tree_insert_recursive(t, node->left, key);
        }
    } else {
        if (node->right == NULL) {
            node->right = new_tree_node(key);
        } else {
            tree_insert_recursive(t, node->right, key);
        }
    }
}

void tree_insert(struct tree* t, int key)
{
    if (t->root == NULL) {
        t->root = new_tree_node(key);
        return;
    }
    struct tree_node* current = t->root;
    struct tree_node* parent = current;
    while (current != NULL) {
        if (key < current->key) {
            parent = current;
            current = current->left;
        } else if (key > current->key) {
            parent = current;
            current = current->right;
        } else {
            current->count++;
            return;
        }
    }
    current = new_tree_node(key);
    if (key < parent->key) {
        parent->left = current;
    } else {
        parent->right = current;
    }
}

struct tree_node* tree_search(struct tree* t, int key)
{
    struct tree_node* node = t->root;
    while (node != NULL) {
        if (key < node->key)
            node = node->left;
        else if (key > node->key)
            node = node->right;
        else
            return node;
    }
    return NULL;
}

struct tree_node* tree_node_remove(struct tree* t, struct tree_node* node, int key)
{
    if (node == NULL)
        return NULL;
    if (key < node->key)
        node->left = tree_node_remove(t, node->left, key);
    else if (key > node->key)
        node->right = tree_node_remove(t, node->right, key);
    else {
        if (node->left == NULL && node->right == NULL) {
            free(node);
            return NULL;
        } else if (node->left == NULL) {
            struct tree_node* temp = node->right;
            free(node);
            return temp;
        } else if (node->right == NULL) {
            struct tree_node* temp = node->left;
            free(node);
            return temp;
        } else {
            struct tree_node* temp = node->right;
            while (temp->left != NULL)
                temp = temp->left;
            node->key = temp->key;
            node->count = temp->count;
            node->right = tree_node_remove(t, node->right, temp->key);
        }
    }
    return node;
}

void tree_remove(struct tree* t, int key)
{
    t->root = tree_node_remove(t, t->root, key);
}

void print_tree_dialog_options()
{
    puts("Выберите опцию:");
    puts("\t1. Добавить элемент в дерево");
    puts("\t2. Удалить элемент из дерева");
    puts("\t3. Найти элемент в дереве");
    puts("\t4. Вывести дерево в наглядном виде");
    puts("\t5. Вывести элементы в порядке возрастания ключей");
    puts("\t6. Генерация нового дерева со случайными значениями");
}

void print_tree_symmetric_key(struct tree_node* node)
{
    if (node == NULL) {
        return;
    }
    if (node->right != NULL)
        print_tree_symmetric_key(node->right);
    printf("%d (%d) ", node->key, node->count);
    if (node->left != NULL)
        print_tree_symmetric_key(node->left);
}

void print_tree_symmetric_full(struct tree_node* node, int level)
{
    if (node->right != NULL)
        print_tree_symmetric_full(node->right, level + 1);
    for (int i = 0; i < level; i++)
        printf("\t");
    printf("%d", node->key);
    if (node->left != NULL)
        printf("(l:%d)", node->left->key);
    if (node->right != NULL)
        printf("(r:%d)", node->right->key);
    printf("\n");
    if (node->left != NULL)
        print_tree_symmetric_full(node->left, level + 1);
}

void gen_elements(struct tree* t)
{
    int el_count;
    printf("Какое количество элементов вы хотите сгенерировать: ");
    scanf("%d", &el_count);
    for (int _ = 0; _ < el_count; _++) {
        tree_insert(t, rand() % 99);
    }
}

void dialog_add_element(struct tree* t) 
{
    int key, choice;
    printf("Введите ключ элемента для добавления: ");
    scanf("%d", &key);
    printf("Выберите способ добавления:\n");
    printf("\t1. Добавление с рекурсией\n");
    printf("\t2. Добавление без рекурсии\n");
    printf("Выберите опцию: ");
    scanf("%d", &choice);
    switch (choice) {
    case 1:
        tree_insert_recursive(t, NULL, key);
        break;
    case 2:
        tree_insert(t, key);
        break;
    default:
        printf("Выбрана неверная опция!\n");
        break;
    }
    printf("Элемент %d добавлен в дерево\n", key);
}

void dialog_remove_element(struct tree* t)
{
    int key;
    printf("Введите ключ элемента для удаления: ");
    scanf("%d", &key);
    tree_remove(t, key);
    printf("Элемент с ключом %d удален из дерева\n", key);
}

void dialog_search_element(struct tree* t)
{
    int key;
    printf("Введите ключ элемента для поиска: ");
    scanf("%d", &key);
    struct tree_node* result = tree_search(t, key);
    if (result != NULL)
        printf("Элемент %d найден, число повторений: %d\n", result->key, result->count);
    else
        printf("Элемент не найден\n");
}

void dialog_mainloop()
{
    int choice;
    struct tree* t = new_tree();
    for (;;) {
        srand(0);
        print_tree_dialog_options();
        printf("Выберите опцию: ");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            dialog_add_element(t);
            break;
        case 2:
            dialog_remove_element(t);
            break;
        case 3:
            dialog_search_element(t);
            break;
        case 4:
            printf("Дерево в наглядном виде:\n");
            print_tree_symmetric_full(t->root, 0);
            printf("\n");
            break;
        case 5:
            printf("Элементы в порядке возрастания ключей:\n");
            print_tree_symmetric_key(t->root);
            printf("\n");
            break;
        case 6:
            t = new_tree();
            gen_elements(t);
            printf("\n");
            break;
        default:
            printf("Неверный выбор, попробуйте снова\n");
            break;
        }
    }
}

int main()
{
    dialog_mainloop();
    return 0;
}
