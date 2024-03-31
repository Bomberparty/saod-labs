#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct tree_node {
    struct tree_node* left_node;
    struct tree_node* right_node;
    int node_index;
};

struct tree_stack {
    int level;
    struct tree_node* node;
    struct tree_stack* next;
};

struct tree_stack* stack_pointer = NULL;

int right_input()
{
    int result;
    char buffer[256];
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        fprintf(stderr, "Ошибка чтения ввода\n");
        exit(1);
    }
    if (sscanf(buffer, "%d", &result) != 1) {
        fprintf(stderr, "Ошибка! Попробуйте заново: ");
        return right_input();
    }
    return result;
}

void create_node(struct tree_node* tree_node, int count)
{
    tree_node->node_index = 11 + rand() % 89;
    count--;
    if (count / 2 + count % 2 > 0) {
        tree_node->left_node = malloc(sizeof(struct tree_node));
        create_node(tree_node->left_node, count / 2 + count % 2);
    }
    if (count / 2 > 0) {
        tree_node->right_node = malloc(sizeof(struct tree_node));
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

void push(struct tree_stack* to_add)
{
    if (stack_pointer == NULL)
        stack_pointer = to_add;
    else {
        to_add->next = stack_pointer;
        stack_pointer = to_add;
    }
}

struct tree_stack* pop()
{
    if (stack_pointer != NULL) {
        struct tree_stack* to_delete = stack_pointer;
        stack_pointer = stack_pointer->next;
        to_delete->next = NULL;
        return to_delete;
    }
    return NULL;
}

void symmetric_without_recursion(struct tree_node* tree, int level)
{
    struct tree_stack* stack = NULL;
    struct tree_stack* temp_stack;

    struct tree_node* temp_node = tree;

    while (1) {
        while (temp_node != NULL) {
            temp_stack = malloc(sizeof(struct tree_stack));
            temp_stack->level = level++;
            temp_stack->node = temp_node;
            push(temp_stack);
            temp_node = temp_node->left_node;
        }

        temp_stack = pop();

        if (temp_stack == NULL)
            break;
        else {
            level = temp_stack->level;
            temp_node = temp_stack->node;

            for (int i = 0; i < level; i++)
                printf("\t");
            printf("%d\n", temp_node->node_index);

            temp_node = temp_node->right_node;
            level++;
        }
    }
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
    tree = malloc(sizeof(struct tree_node));

    printf("Введите количество вершин: \n");
    int count = right_input();

    while (count <= 0) {
        printf("Ошибка ввода: число вершин не может быть отрицательным или равным нулю. Попробуйте снова: \n");
        count = right_input();
    }

    create_node(tree, count);

    return tree;
}

int main()
{
    struct tree_node* tree = NULL;

    int users_answer;

    do {
        system("clear");

        printf("Выберите, пожалуйста, необходимое действие: \n"
               "1 - Создать дерево.\n"
               "2 - Произвести обход в прямом направлении.\n"
               "3 - Произвести обход в симметричном направлении.\n"
               "4 - Произвести обход в обратно-симметричном направлении.\n"
               "5 - Произвести обход в симметричном направлении, не используя рекурсию.\n"
               "0 - Завершить работу программы.\n");
        users_answer = right_input();

        system("clear");

        switch (users_answer) {
        case 0:
            return 0;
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
        case 5:
            if (tree != NULL)
                symmetric_without_recursion(tree, 0);
            else
                printf("Ошибка: сначала необходимо создать дерево.\n");
            break;
        default:
            printf("Ошибка ввода: выбранной опции не существует.\n");
        }

        printf("Нажмите Enter для продолжения...");
        getchar();
    } while (users_answer != 0);

    return 0;
}