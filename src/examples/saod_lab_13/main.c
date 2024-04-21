#include <stdio.h>
#include <stdlib.h>

void read_key()
{
    puts("Нажмите клавишу Enter, чтобы продолжить...");
    getchar();
    getchar();
}

struct tree_node
{
    int value;
    struct tree_node *next_parent;
    struct tree_node *next_child;
};

struct tree_node *new_tree_node(int value)
{
    struct tree_node *node = (struct tree_node *)malloc(sizeof(struct tree_node));
    node->value = value;
    node->next_parent = NULL;
    node->next_child = NULL;
    return node;
}

struct tree_node *root = NULL;

void add_child(struct tree_node *parent, int child_value)
{
    struct tree_node *child = new_tree_node(child_value);

    if (parent->next_child == NULL)
    {
        parent->next_child = child;
    }
    else
    {
        struct tree_node *last_child = parent->next_child;
        while (last_child->next_child != NULL)
            last_child = last_child->next_child;
        last_child->next_child = child;
    }

    if (root == NULL)
    {
        root = child;
    }
    else
    {
        struct tree_node *existing_child = root;
        while (existing_child != NULL)
        {
            if (existing_child->value == child_value)
                break;
            existing_child = existing_child->next_parent;
        }
        if (existing_child == NULL)
        {
            child->next_parent = root;
            root = child;
        }
        else
        {
            child->next_parent = existing_child;
        }
    }
}

void remove_node(int value)
{
    struct tree_node *node = root;
    struct tree_node *prev_parent = NULL;
    struct tree_node *prev_child = NULL;

    while (node != NULL)
    {
        if (node->value == value)
        {
            if (prev_parent == NULL)
                root = node->next_parent;
            else
                prev_parent->next_parent = node->next_parent;

            struct tree_node *child = node->next_child;
            while (child != NULL)
            {
                struct tree_node *next_child = child->next_child;
                struct tree_node *parent_node = root;
                while (parent_node != NULL)
                {
                    if (parent_node->next_child == child)
                        break;
                    parent_node = parent_node->next_parent;
                }
                if (parent_node == NULL)
                    root = child;
                else
                    parent_node->next_child = child;
                child->next_parent = root;
                child = next_child;
            }

            if (prev_child == NULL)
                node->next_child = NULL;
            else
                prev_child->next_child = NULL;

            free(node);
            return;
        }
        prev_parent = node;
        node = node->next_parent;
    }

    printf("Node with value %d not found\n", value);
}

void print_tree()
{
    struct tree_node *parent = root;
    while (parent != NULL)
    {
        printf("%d: ", parent->value);
        struct tree_node *child = parent->next_child;
        while (child != NULL)
        {
            printf("%d ", child->value);
            child = child->next_child;
        }
        putchar('\n');
        parent = parent->next_parent;
    }
}

struct tree_node *find_node(int value)
{
    struct tree_node *node = root;
    while (node != NULL)
    {
        if (node->value == value)
            return node;
        node = node->next_parent;
    }
    return NULL;
}

void tree_dialog_options()
{
    puts("Available options:");
    puts("\t1. Add new child node");
    puts("\t2. Remove node");
    puts("\t3. Print tree");
    puts("\t4. Find node");
    puts("\t5. Exit");
}

void dialog_add_child_node()
{
    int parent_value, child_value;
    printf("Enter parent node value: ");
    scanf("%d", &parent_value);
    printf("Enter new child node value: ");
    scanf("%d", &child_value);
    struct tree_node *parent_node = find_node(parent_value);
    if (parent_node != NULL)
        add_child(parent_node, child_value);
    else
        printf("Parent node %d not found\n", parent_value);
}

void dialog_remove_value()
{
    int child_value;
    printf("Enter node value to remove: ");
    scanf("%d", &child_value);
    remove_node(child_value);
}

void dialog_find_value()
{
    int child_value;
    printf("Enter node value to find: ");
    scanf("%d", &child_value);
    struct tree_node *found = find_node(child_value);
    if (found != NULL)
        printf("Node %d found\n", found->value);
    else
        printf("Node %d not found\n", child_value);
}

void dialog_mainloop()
{
    int opt;

    for (;;)
    {
        printf("\033[2J\033[H");
        tree_dialog_options();
        printf("Choose an option: ");
        scanf("%d", &opt);
        switch (opt)
        {
        case 1:
            printf("\033[2J\033[H");
            dialog_add_child_node();
            read_key();
            break;
        case 2:
            printf("\033[2J\033[H");
            dialog_remove_value();
            break;
        case 3:
            printf("\033[2J\033[H");
            print_tree();
            read_key();
            break;
        case 4:
            printf("\033[2J\033[H");
            dialog_find_value();
            read_key();
            break;
        case 5:
            return;
        default:
            printf("\033[2J\033[H");
            puts("Invalid option!");
            break;
        }
    }
}

int main()
{
    root = new_tree_node(1);
    dialog_mainloop();
    return 0;
}