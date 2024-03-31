#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

struct tree_node {
    struct tree_node* left_node;
    struct tree_node* right_node;
    int node_index;
};

void lab_9_print_options()
{
    puts("Список доступных опций:");
    puts("\t1. Создать дерево.");
    puts("\t2. Произвести обход в прямом направлении.");
    puts("\t3. Произвести обход в симметричном направлении.");
    puts("\t4. Произвести обход в обратно-симметричном направлении.");
}

int right_input()
{
    int result;
    printf("Выберите предпочитаемую опцию: ");
    if (scanf("%d", &result) != 1) {
        while (getchar() != '\n')
            ;
        printf("Ошибка!\n");
        printf("Нажмите Enter для продолжения...");
        getchar();
        printf("Попробуйте заново: ");
        return right_input();
    }
    return result;
}

void create_node(struct tree_node* tree_node, int count)
{
    tree_node->node_index = 11 + rand() % 89;
    count--;
    if (count / 2 + count % 2 > 0) {
        tree_node->left_node = (struct tree_node*)malloc(sizeof(struct tree_node));
        tree_node->left_node->left_node = NULL;
        tree_node->left_node->right_node = NULL;
        create_node(tree_node->left_node, count / 2 + count % 2);
    }
    if (count / 2 > 0) {
        tree_node->right_node = (struct tree_node*)malloc(sizeof(struct tree_node));
        tree_node->right_node->left_node = NULL;
        tree_node->right_node->right_node = NULL;
        create_node(tree_node->right_node, count / 2);
    }
}

void show_straight(struct tree_node* tree, int level)
{
    for (int i = 0; i < level; i++)
        printf("\t");
    printf("%d\n", tree->node_index);
    if (tree->left_node != NULL)
        show_straight(tree->left_node, level + 1);
    if (tree->right_node != NULL)
        show_straight(tree->right_node, level + 1);
}

void show_symmetric(struct tree_node* tree, int level)
{
    if (tree->left_node != NULL)
        show_symmetric(tree->left_node, level + 1);
    for (int i = 0; i < level; i++)
        printf("\t");
    printf("%d\n", tree->node_index);
    if (tree->right_node != NULL)
        show_symmetric(tree->right_node, level + 1);
}

void show_reverse_symmetric(struct tree_node* tree, int level)
{
    if (tree->right_node != NULL)
        show_reverse_symmetric(tree->right_node, level + 1);

    for (int i = 0; i < level; i++)
        printf("\t");
    printf("%d\n", tree->node_index);

    if (tree->left_node != NULL)
        show_reverse_symmetric(tree->left_node, level + 1);
}

void delete_tree(struct tree_node* tree)
{
    if (tree->left_node != NULL)
        delete_tree(tree->left_node);

    if (tree->right_node != NULL)
        delete_tree(tree->right_node);

    free(tree);
}

struct tree_node* create_tree(struct tree_node* tree)
{
    tree = (struct tree_node*)malloc(sizeof(struct tree_node));
    tree->left_node = NULL;
    tree->right_node = NULL;

    printf("Введите количество вершин: ");
    int count = right_input();

    while (count <= 0) {
        printf("Ошибка ввода: число вершин не может быть отрицательным или равным нулю. Попробуйте снова: ");
        count = right_input();
    }

    create_node(tree, count);
    return tree;
}

int main()
{
    int ans;
    srand(time(NULL));
    struct tree_node* tree = NULL;

    do {
        printf("\033[2J\033[H");
        lab_9_print_options();
        ans = right_input();
        printf("\033[2J\033[H");
        switch (ans) {
        case 1:
            if (tree != NULL)
                delete_tree(tree);
            tree = create_tree(tree);
            break;
        case 2:
            if (tree != NULL)
                show_straight(tree, 0);
            else
                printf("Ошибка: сначала необходимо создать дерево.\n");
            break;
        case 3:
            if (tree != NULL)
                show_symmetric(tree, 0);
            else
                printf("Ошибка: сначала необходимо создать дерево.\n");
            break;
        case 4:
            if (tree != NULL)
                show_reverse_symmetric(tree, 0);
            else
                printf("Ошибка: сначала необходимо создать дерево.\n");
            break;
        default:
            printf("Ошибка ввода: выбранной опции не существует.\n");
        }

        printf("Нажмите Enter для продолжения...");
        getchar();
        getchar();
    } while (ans != 0);

    if (tree != NULL)
        delete_tree(tree);

    return 0;
}