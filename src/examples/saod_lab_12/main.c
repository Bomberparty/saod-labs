#include <stdio.h>
#include <stdlib.h>

struct bstree_node {
    int key;
    int count;
    struct bstree_node* left;
    struct bstree_node* right;
};

struct bstree_node* new_bstree_node(int key)
{
    struct bstree_node* node = (struct bstree_node*)malloc(sizeof(struct bstree_node));
    node->key = key;
    node->count = 1;
    node->left = NULL;
    node->right = NULL;
    return node;
};

void read_key()
{
    puts("Нажмите клавишу Enter, чтобы продолжить...");
    getchar();
    getchar();
}

void bstree_insert(struct bstree_node** root, int key)
{
    if (*root == NULL) {
        *root = new_bstree_node(key);
        return;
    }

    if (key < (*root)->key)
        bstree_insert(&(*root)->left, key);
    else if (key > (*root)->key)
        bstree_insert(&(*root)->right, key);
    else
        (*root)->count++;
}

struct bstree_node* bstree_search(struct bstree_node* root, int key)
{
    if (root == NULL || root->key == key)
        return root;

    if (key < root->key)
        return bstree_search(root->left, key);
    else
        return bstree_search(root->right, key);
}

void bstree_inorder(struct bstree_node* root)
{
    if (root != NULL) {
        bstree_inorder(root->left);
        printf("%d (%d) ", root->key, root->count);
        bstree_inorder(root->right);
    }
}

void bstree_reverse_inorder(struct bstree_node* root)
{
    if (root != NULL) {
        bstree_reverse_inorder(root->right);
        printf("%d\n", root->key);
        bstree_reverse_inorder(root->left);
    }
}

struct bstree_node* bstree_minimum(struct bstree_node* root)
{
    struct bstree_node* current = root;
    while (current && current->left != NULL)
        current = current->left;
    return current;
}

struct bstree_node* bstree_delete(struct bstree_node* root, int key)
{
    if (root == NULL)
        return root;

    if (key < root->key)
        root->left = bstree_delete(root->left, key);
    else if (key > root->key)
        root->right = bstree_delete(root->right, key);
    else {
        if (root->left == NULL) {
            struct bstree_node* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            struct bstree_node* temp = root->left;
            free(root);
            return temp;
        }

        struct bstree_node* temp = bstree_minimum(root->right);
        root->key = temp->key;
        root->count = temp->count;
        root->right = bstree_delete(root->right, temp->key);
    }
    return root;
}

void bstree_dialog_options()
{
    puts("Список доступных опций: ");
    puts("\t1. Вывод текущего состояния дерева");
    puts("\t2. Поиск элемента в дереве");
    puts("\t3. Добавление нового элемента в дерево");
    puts("\t4. Вывод дерева в наглядном виде");
    puts("\t5. Вывод элементов дерева в одну строку");
    puts("\t6. Удаление элемента из дерева");
}

void bstree_dialog_mainloop()
{
    int opt_i, key;
    struct bstree_node* root = NULL;

    for (;;) {
        printf("\033[2J\033[H");
        bstree_dialog_options();
        printf("Выберите предпочитаемую опцию: ");
        scanf("%d", &opt_i);

        switch (opt_i) {
        case 1:
            printf("\033[2J\033[H");
            if (root == NULL)
                puts("Дерево пусто!");
            else
                puts("Дерево не пусто.");
            read_key();
            break;
        case 2:
            printf("\033[2J\033[H");
            printf("Введите ключ для поиска: ");
            scanf("%d", &key);
            struct bstree_node* found = bstree_search(root, key);
            if (found)
                printf("Элемент с ключом %d найден, счетчик: %d\n", found->key, found->count);
            else
                printf("Элемент с ключом %d не найден\n", key);
            read_key();
            break;
        case 3:
            printf("\033[2J\033[H");
            printf("Введите ключ для добавления: ");
            scanf("%d", &key);
            bstree_insert(&root, key);
            printf("Элемент с ключом %d добавлен\n", key);
            read_key();
            break;
        case 4:
            printf("\033[2J\033[H");
            puts("Дерево в наглядном виде:");
            bstree_reverse_inorder(root);
            read_key();
            break;
        case 5:
            printf("\033[2J\033[H");
            puts("Элементы дерева в одну строку:");
            bstree_inorder(root);
            putchar('\n');
            read_key();
            break;
        case 6:
            printf("\033[2J\033[H");
            printf("Введите ключ для удаления: ");
            scanf("%d", &key);
            root = bstree_delete(root, key);
            printf("Элемент с ключом %d удален\n", key);
            read_key();
            break;
        default:
            puts("Выбрана неверная опция!");
            read_key();
            break;
        }
    }
}

int main()
{
    bstree_dialog_mainloop();
    return 0;
}