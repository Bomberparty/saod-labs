#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct tree_node
{
    int value;
    struct tree_node *next_parent;
    struct tree_node *next_child;
};

struct tree
{
    struct tree_node *root;
};

void read_key()
{
    puts("Нажмите клавишу Enter, чтобы продолжить...");
    getchar();
    getchar();
}

struct tree_node *new_tree_node(int val, struct tree_node *next_child, struct tree_node *next_parent)
{
    struct tree_node *h_pt = (struct tree_node *)malloc(sizeof(struct tree_node));
    h_pt->value = val;
    h_pt->next_child = next_child;
    h_pt->next_parent = next_parent;
    return h_pt;
}

struct tree *new_tree()
{
    struct tree *h_tr = (struct tree *)malloc(sizeof(struct tree));
    h_tr->root = new_tree_node(1, NULL, NULL);
    return h_tr;
}

struct tree_node *tree_find(struct tree *self, int query)
{
    struct tree_node *current = self->root;
    if (self->root->value == query)
    {
        return current;
    }
    while (current->next_parent != NULL)
    {
        struct tree_node *current_child = current;
        while (current_child->next_child != NULL)
        {
            if (current_child->value == query)
            {
                return current_child;
            }
            current_child = current_child->next_child;
        }
        current = current->next_parent;
    }
    struct tree_node *res = (struct tree_node *)malloc(sizeof(struct tree_node));
    res->value = -1;
    res->next_child = res;
    res->next_parent = res;
    return res;
}

struct tree_node *tree_find_parent(struct tree *self, struct tree_node *child)
{
    struct tree_node *current = self->root;
    while (current->next_parent != NULL)
    {
        struct tree_node *current_child = current->next_child;
        while (current_child->next_child != NULL)
        {
            if (current_child->next_child == child)
            {
                return current;
            }
            current_child = current_child->next_child;
        }
        current = current->next_parent;
    }
    struct tree_node *res = (struct tree_node *)malloc(sizeof(struct tree_node));
    res->value = -1;
    res->next_child = res;
    res->next_parent = res;
    return res;
}


void print_dialog_options()
{
    puts("\t1. Добавление новой вершины");
    puts("\t2. Удаление вершины");
    puts("\t3. Вывод всех вершин с указанием родительских связей");
    puts("\t4. Поиск заданной вершины");
}

void dialog_add_child(struct tree *self)
{
    int parent_val = 0;
    int child_val = 0;
    printf("\033[2J\033[H");
    printf("Введите значение добавляемой вершины: ");
    scanf("%d", &child_val);
    printf("Введите значение вершины-родителя: ");
    scanf("%d", &parent_val);
    struct tree_node *current = self->root;
    while (current->next_parent != NULL)
    {
        if (current->value == parent_val)
        {
            current->next_child = new_tree_node(child_val, NULL, NULL);
            return;
        }
        struct tree_node *current_child = current;
        while (current_child->next_child != NULL)
        {
            if (current_child->value == parent_val)
            {
                current->next_parent = new_tree_node(parent_val, new_tree_node(child_val, NULL, NULL), NULL);
                current_child->next_parent = current->next_parent;
                return;
            }
            current_child = current_child->next_child;
        }
        current = current->next_parent;
    }
    printf("Вершина с ключом %d не найдена!\n", parent_val);
    read_key();
}

void dialog_delete_node(struct tree *self)
{
    int del_val = 0;
    printf("\033[2J\033[H");
    printf("Вершину с каким значением вы бы хотели удалить: ");
    scanf("%d", &del_val);
    struct tree_node *current = self->root;
    if (self->root->value == del_val)
    {
        puts("Данная вершина является корневой! Её нельзя удалить!");
        read_key();
        return;
    }
    while (current->next_parent != NULL)
    {
        if (current->value == del_val)
        {
        }
        struct tree_node *current_child = current;
        while (current_child->next_child->next_child != NULL)
        {
            if (current_child->next_child->value == del_val)
            {
                struct tree_node *ccparent = tree_find_parent(self, current_child->next_child);
                struct tree_node *cc_next = current_child->next_child;
                current_child->next_child = cc_next->next_child;
            }
            current_child = current_child->next_child;
        }
        current = current->next_parent;
    }
}

void dialog_print_tree()
{
}

void dialog_find_node()
{
}

void lab_dialog_mainloop()
{
    int opt_i = 0;
    struct tree *head_tree = (struct tree *)malloc(sizeof(struct tree));
    printf("\033[2J\033[H");
    puts("Список доступных опций: ");
    print_dialog_options();
    printf("Выберите предпочитаемую опцию: ");
    scanf("%d", &opt_i);
    switch (opt_i)
    {
    case 1:
        dialog_add_child(head_tree);
        break;
    case 2:
        dialog_delete_node(head_tree);
        break;
    case 3:
        dialog_print_tree();
        break;
    case 4:
        dialog_find_node();
        break;
    default:
        puts("Неверная опция!");
        read_key();
        break;
    }
}

int main()
{
    lab_dialog_mainloop();
    return 0;
}