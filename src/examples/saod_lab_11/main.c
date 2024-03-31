#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

struct node {
    struct node* left;
    struct node* right;
    int index;
};

struct node* tree = NULL;

int right_input()
{
    int result;
    char buffer[100];
    if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        if (sscanf(buffer, "%d", &result) == 1) {
            return result;
        }
    }
    printf("Ошибка!\n");
    while (getchar() != '\n')
        ; // Очистка входного буфера
    return right_input();
}

int get_users_choice()
{
    int result;
    do {
        result = right_input();
        if (result != 1 && result != 2)
            printf("Ошибка! Попробуйте снова: ");
    } while (result != 1 && result != 2);
    return result;
}

struct node* search(struct node* tree, int index_to_find)
{
    if (tree->index == index_to_find)
        return tree;

    if (tree->left != NULL) {
        struct node* result = search(tree->left, index_to_find);
        if (result != NULL)
            return result;
    }

    if (tree->right != NULL) {
        struct node* result = search(tree->right, index_to_find);
        if (result != NULL)
            return result;
    }

    return NULL;
}

void create(struct node* tree, int count)
{
    count--;
    tree->index = 10 + rand() % 89;
    if (count / 2 + count % 2 > 0) {
        tree->left = malloc(sizeof(struct node));
        create(tree->left, count / 2 + count % 2);
    }
    if (count / 2 > 0) {
        tree->right = malloc(sizeof(struct node));
        create(tree->right, count / 2);
    }
}

void show_straight(struct node* tree, int level)
{
    for (int i = 0; i < level; i++)
        printf("\t");
    printf("%d\n", tree->index);
    if (tree->left != NULL)
        show_straight(tree->left, level + 1);
    if (tree->right != NULL)
        show_straight(tree->right, level + 1);
}

void show_symmetric(struct node* tree, int level)
{
    if (tree->left != NULL)
        show_symmetric(tree->left, level + 1);
    for (int i = 0; i < level; i++)
        printf("\t");
    printf("%d\n", tree->index);
    if (tree->right != NULL)
        show_symmetric(tree->right, level + 1);
}

void show_reverse_symmetric(struct node* tree, int level)
{
    if (tree->right != NULL)
        show_reverse_symmetric(tree->right, level + 1);
    for (int i = 0; i < level; i++)
        printf("\t");
    printf("%d\n", tree->index);
    if (tree->left != NULL)
        show_reverse_symmetric(tree->left, level + 1);
}

void delete_tree(struct node* tree)
{
    if (tree->left != NULL)
        delete_tree(tree->left);
    if (tree->right != NULL)
        delete_tree(tree->right);
    free(tree);
}

void create_tree()
{
    tree = malloc(sizeof(struct node));

    printf("Введите, пожалуйста, количество вершин: \n");
    int count = right_input();

    while (count <= 0) {
        printf("Количество вершин не может быть неположительным! Попробуйте снова: \n");
        count = right_input();
    }

    create(tree, count);
}

void find_node(struct node* tree)
{
    printf("Введите, пожалуйста, индекс искомой вершины: \n");
    int index_to_find = right_input();

    struct node* result = search(tree, index_to_find);
    if (result == NULL)
        printf("%d не найдено!\n", index_to_find);
    else
        printf("%d найдено!\n", index_to_find);
}

void add_node(struct node** tree)
{
    struct node* temp = NULL;
    if (*tree == NULL) {
        *tree = malloc(sizeof(struct node));
        temp = *tree;
    } else {
        if (tree != NULL) {
            printf("Введите индекс искомой вершины: ");
            int index_to_find = right_input();

            struct node* found_node = search(*tree, index_to_find);
            if (found_node == NULL) {
                printf("Искомая вершина не найдена!\n");
                return;
            } else {
                if (found_node->left == NULL && found_node->right == NULL) {
                    printf("Выберите, пожалуйста, необходимое действие:\n");
                    printf("1. Добавить в левое связующее поле. \n");
                    printf("2. Добавить в правое связующее поле. \n");
                    int choice = get_users_choice();

                    if (choice == 1) {
                        found_node->right = malloc(sizeof(struct node));
                        temp = found_node->right;
                    } else {
                        found_node->left = malloc(sizeof(struct node));
                        temp = found_node->left;
                    }
                } else if (found_node->left != NULL && found_node->right == NULL) {
                    found_node->right = malloc(sizeof(struct node));
                    temp = found_node->right;
                } else if (found_node->right != NULL && found_node->left == NULL) {
                    found_node->left = malloc(sizeof(struct node));
                    temp = found_node->left;
                } else {
                    printf("Добавление невозможно: обя связующих поля заняты!\n");
                    return;
                }
            }
        }
    }

    printf("Введите индекс созданной вершины: ");
    int _index = right_input();
    temp->index = _index;
    printf("%d добавлено!\n", _index);
}

int main()
{
    tree = NULL;

    int menu_point;

    do {
        system("clear"); // Очистка терминала на Linux

        printf("1. Создать дерево\n");
        printf("2. Добавить вершину\n");
        printf("3. Поиск\n");
        printf("4. Обход в прямом направлении\n");
        printf("5. Обход в симметричном направлении\n");
        printf("6. Обход в обратно-симметричном направлении\n");
        printf("7. Удалить дерево\n");
        printf("0. Выход\n");
        menu_point = right_input();

        system("clear"); // Очистка терминала на Linux

        switch (menu_point) {
        case 0:
            return 0;
        case 1:
            if (tree != NULL)
                delete_tree(tree);
            create_tree();
            break;
        case 2:
            add_node(&tree);
            break;
        case 3:
            if (tree != NULL)
                find_node(tree);
            else
                printf("Дерево не создано!\n");
            break;
        case 4:
            if (tree != NULL)
                show_straight(tree, 0);
            else
                printf("Дерево не создано!\n");
            break;
        case 5:
            if (tree != NULL)
                show_symmetric(tree, 0);
            else
                printf("Дерево не создано!\n");
            break;
        case 6:
            if (tree != NULL)
                show_reverse_symmetric(tree, 0);
            else
                printf("Дерево не создано!\n");
            break;
        case 7:
            if (tree != NULL) {
                delete_tree(tree);
                tree = NULL;
            } else
                printf("Дерево не создано!\n");
            break;
        default:
            printf("Ошибка\n");
        }

        puts("Нажмите Enter, чтобы продолжить...");
        getchar();
    } while (menu_point != 0);

    return 0;
}