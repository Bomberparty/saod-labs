#include "dialog_tree.h"
#include "tree.h"
#include "typedefs.h"
#include <stdbool.h>
#include <stdio.h>

void dialog_tree_add_node(struct tree_node** root)
{
    struct tree_node* old_node;
    bool is_left;
    char ans;
    int data;

    if (*root == NULL) {
        printf("[ДОБАВЛЕНИЕ|NEW_TREE] Дерево пустое, введите значение корневого элемента: ");
        scanf("%d", &data);
        *root = tree_node_create(data);
        return;
    }

    printf("[ДОБАВЛЕНИЕ] Введите искомый элемент: ");
    scanf("%d", &data);
    if (!tree_find(*root, data, &old_node)) {
        puts("[ДОБАВЛЕНИЕ|ОШИБКА] Элемент не найден");
        return;
    }
    if (old_node->left != NULL && old_node->right != NULL) {
        puts("[ДОБАВЛЕНИЕ|ОШИБКА] Оба места под потомка уже заняты, попробуйте другой узел дерева!");
        return;
    }

    if (old_node->left == NULL && old_node->right == NULL) {
        printf("[ДОБАВЛЕНИЕ] Добавить элемент в качестве левого потомка (Y/n): ");
        scanf(" %c", &ans);
        is_left = true;
        if (ans == 'n' | ans == 'N')
            is_left = false;
    } else if (old_node->left == NULL)
        is_left = true;
    else
        is_left = false;

    printf("[ДОБАВЛЕНИЕ] Введите значение нового элемента: ");
    scanf("%d", &data);

    tree_add_node(old_node, is_left, data);
    puts("[ДОБАВЛЕНИЕ/УСПЕХ] Элемент добавлен");
}

void dialog_tree_print(struct tree_node** root)
{
    if (*root == NULL)
        puts("[ВЫВОД/ЗАЧЕМ?] Дерево пусто");
    puts("");
    tree_iter_rev_sym_order(*root, 0);
}

void dialog_tree_find(struct tree_node** root)
{
    struct tree_node* node;
    int data;

    if (*root == NULL) {
        puts("[ПОИСК/ЗАЧЕМ?] Дерево пусто");
        return;
    }

    printf("[ПОИСК] Введите значение искомого элемента: ");
    scanf("%d", &data);

    if (tree_find(*root, data, &node))
        puts("[ПОИСК/УСПЕХ] Элемент найден");
    else
        puts("[ПОИСК/НЕУДАЧА] Элемент отсутстввует в дереве!");
}

void dialog_tree_remove(struct tree_node** root)
{
    if (*root == NULL) {
        puts("[УДАЛЕНИЕ/ЗОЧЕМ] Дерево уже пустое");
        return;
    }
    tree_remove(*root);
    *root = NULL;
    puts("[УДАЛЕНИЕ/УСПЕХ] Дерево успешно удалено");
}

void dialog_tree_start()
{
    struct tree_node* root;
    int ans;

    root = NULL;
    for (;;) {
        puts("[ИНФО] Выберите действие:");
        puts("\t1. Добавить потомка");
        puts("\t2. Поиск элемента");
        puts("\t3. Рекурсивный вывод дерева в обратно-симметричном порядке");
        puts("\t4. Уничтожение дерева");

        printf("[ИНФО|ВЫБОР] Выберите предпочитаемую опцию: ");

        if (scanf("%d", &ans) == EOF)
            break;
        if (ans < 1 | ans > 4)
            puts("Нет такой опции");
        if (ans == 1)
            dialog_tree_add_node(&root);
        if (ans == 2)
            dialog_tree_find(&root);
        if (ans == 3)
            dialog_tree_print(&root);
        if (ans == 4)
            dialog_tree_remove(&root);
        puts("[ИНФО] Нажмите Enter, чтобы продолжить...");
        getchar();
        if (getchar() == EOF)
            break;
        printf(CONSOLE_CLEAR);
    }

    puts("Выход");
    tree_remove(root);
}

int main()
{
    dialog_tree_start();
}