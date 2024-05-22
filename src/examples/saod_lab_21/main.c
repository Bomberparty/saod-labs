#include "main.h"

/* New b-tree */
btree_t*
new_btree(int order)
{
    btree_t* ptr = (btree_t*)malloc(sizeof(btree_t));
    ptr->order = order;
    ptr->root = new_btree_node_null(ptr);
    ptr->root->is_leaf = true;
    return ptr;
}

/* New b-tree node with all nulls */
btree_node_t*
new_btree_node_null(btree_t* self)
{
    btree_node_t* ptr = (btree_node_t*)malloc(sizeof(btree_node_t));
    ptr->keys = (int*)malloc(sizeof(int) * (self->order * 2 + 1));
    ptr->children = (btree_node_t**)malloc(sizeof(btree_node_t*) * (self->order * 2 + 1));
    for (int i = 0; i < (self->order * 2 + 1); i++)
        ptr->keys[i] = 0;
    for (int i = 0; i < (self->order * 2 + 1); i++)
        ptr->children[i] = NULL;
    ptr->num_keys = 0;
    ptr->is_leaf = false;
    ptr->parent = NULL;
    ptr->num_children = 0;
    return ptr;
}

/* New b-tree node with some nulls / without nulls at all

notice: self and is_leaf should be initialtized */
btree_node_t*
new_btree_node(btree_t* self,
    bool is_leaf,
    int* keys,
    int num_keys,
    btree_node_t* parent,
    btree_node_t** children,
    int num_children)
{
    btree_node_t* ptr = (btree_node_t*)malloc(sizeof(btree_node_t));
    ptr->is_leaf = is_leaf;
    if (keys == NULL) {
        ptr->keys = (int*)malloc(sizeof(int) * (self->order * 2 + 1));
        ptr->num_keys = 0;
    } else {
        ptr->keys = keys;
        ptr->num_keys = num_keys;
    }
    ptr->parent = parent;
    if (children == NULL) {
        ptr->children = (btree_node_t**)malloc(sizeof(btree_node_t*) * (self->order * 2 + 1));
        ptr->num_children = 0;
    } else {
        ptr->children = children;
        ptr->num_children = num_children;
    }
    return ptr;
}

/* Search in b-tree

NULL to current, if starting a search */
btree_node_t*
btree_search(btree_t* self, btree_node_t* current, int query)
{
    if (current == NULL)
        current = self->root;
    int i = 0;
    while (query > current->keys[i])
        i++;
    if (query == current->keys[i])
        return current;
    if (current->is_leaf)
        return NULL;
    return btree_search(self, current->children[i], query);
}

/* Insertion into b-tree */
void btree_insert(btree_t* self, int key)
{
    btree_node_t* current = self->root;
    while (!(current->is_leaf)) {
        int i = 0;
        while (key > current->keys[i] && current->keys[i] != 0)
            i++;
        if (current->children[i] == NULL) {
            current->children[i] = new_btree_node_null(self);
            current->children[i]->is_leaf = true;
            current->children[i]->keys[0] = key;
            current->children[i]->num_keys++;
            current->children[i]->parent = current;
            current->num_children++;
            return;
        } else {
            current = current->children[i];
        }
    }
    if (current->num_keys < (self->order * 2)) {
        __btree_insert_nonfull(self, current, NULL, NULL, key);
    } else {
        __btree_split_node(self, current, NULL, NULL, key);
    }
}

void __btree_insert_nonfull(btree_t* self,
    btree_node_t* target,
    btree_node_t* l_child,
    btree_node_t* r_child,
    int key)
{
    int i = 0;
    while (target->keys[i] < key && target->keys[i] != 0)
        i++;
    if (target->keys[i]) {
        for (int j = self->order * 2; j > i; j--)
            target->keys[j] = target->keys[j - 1];
    }
    target->keys[i] = key;
    target->num_keys++;
    if (l_child != NULL && r_child != NULL) {
        int j = target->num_children - 1;
        while (target->children[j] != NULL) {
            target->children[j + 1] = target->children[j];
            j--;
        }
        target->children[j] = l_child;
        target->children[j + 1] = r_child;
        target->num_children++;
    }
}

void __btree_delete_target(btree_t* self, btree_node_t* target)
{
    btree_node_t* parent = target->parent;
    if (parent == NULL)
        return;
    int i = 0;
    while (parent->children[i] != target)
        i++;
    parent->children[i] = NULL;
    free(target);
}

void __btree_split_node(btree_t* self,
    btree_node_t* target,
    btree_node_t* l_child,
    btree_node_t* r_child,
    int key)
{
    if (target != NULL) {
        // Добавление ключа в исходную вершину
        int i = 0;
        while (target->keys[i] < key)
            i++;
        if (target->keys[i]) {
            for (int j = (self->order * 2); j > i; j--)
                target->keys[j] = target->keys[j - 1];
        }
        target->keys[i] = key;
        // Разделение вершины на условную правую и левую часть
        int middle = target->keys[self->order];
        int* left_node = (int*)malloc(sizeof(int) * self->order);
        for (int j = 0; j < self->order; j++)
            left_node[j] = target->keys[j];
        int* right_node = (int*)malloc(sizeof(int) * self->order);
        for (int j = self->order + 1; j < (self->order * 2 + 1); j++)
            right_node[j - self->order - 1] = target->keys[j];
        btree_node_t* new_l_ch;
        btree_node_t* new_r_ch;
        btree_node_t* parent = target->parent;
        if (target->is_leaf) {
            new_l_ch = new_btree_node(self, target->is_leaf, left_node, self->order, target->parent, NULL, 0);
            new_r_ch = new_btree_node(self, target->is_leaf, right_node, self->order, target->parent, NULL, 0);
            __btree_delete_target(self, target);
        } else {
            // Добавление детей в потомочные вершины, которые будут переданы в родительнскую
            btree_node_t** both_children = (btree_node_t**)malloc(sizeof(btree_node_t*) * (self->order * 2 + 2));
            btree_node_t** left_children = (btree_node_t**)malloc(sizeof(btree_node_t*) * (self->order + 1));
            btree_node_t** right_children = (btree_node_t**)malloc(sizeof(btree_node_t*) * (self->order + 1));
            // Добавление в общий массив со сдвинутым указателем
            int j = 0;
            int k = 0;
            while (j < (self->order * 2 + 1)) {
                if (target->children[j] == NULL) {
                    both_children[k++] = l_child;
                    both_children[k++] = r_child;
                    j++;
                } else {
                    both_children[k++] = target->children[j++];
                }
            }
            // Разделение массивов
            for (j = 0; j < (self->order * 2 + 2); j++) {
                if (j < (self->order + 1)) {
                    left_children[j] = both_children[j];
                } else {
                    right_children[j - (self->order + 1)] = both_children[j];
                }
            }
            new_l_ch = new_btree_node(self, target->is_leaf, left_node, self->order, target->parent, left_children, self->order + 1);
            new_r_ch = new_btree_node(self, target->is_leaf, right_node, self->order, target->parent, right_children, self->order + 1);
            __btree_delete_target(self, target);
        }
        if (parent != NULL && parent->num_keys < (self->order * 2)) {
            __btree_insert_nonfull(self, parent, new_l_ch, new_r_ch, middle);
        } else {
            if (parent != NULL)
                parent->num_children++;
            __btree_split_node(self, parent, new_l_ch, new_r_ch, middle);
        }
    } else {
        // Создание нового корня, если ссылка на `target` занулена
        btree_node_t* new_root = new_btree_node_null(self);
        new_root->keys[0] = key;
        new_root->num_keys = 1;
        new_root->children[0] = l_child;
        l_child->parent = new_root;
        new_root->children[1] = r_child;
        r_child->parent = new_root;
        new_root->num_children = 2;
        btree_node_t* old_root = self->root;
        self->root = new_root;
        free(old_root);
    }
}

/* A b-tree output with `<stdio.h>`

`current = self->root` and `level = 0` to initialize */
void btree_print(btree_t* self, btree_node_t* current, int level)
{
    if (!(current->is_leaf)) {
        for (int i = current->num_children - 1; i > 0; i--)
            btree_print(self, current->children[i], level + 1);
    }
    for (int i = 0; i < level; i++) {
        printf("\t");
    }
    for (int i = 0; i < current->num_keys; i++) {
        printf("%d\n", current->keys[i]);
    }
}

int main()
{
    btree_t* self = new_btree(2);
    btree_insert(self, 10);
    btree_insert(self, 20);
    btree_insert(self, 30);
    btree_insert(self, 40);
    btree_insert(self, 6);
    btree_insert(self, 7);
    btree_insert(self, 8);
    btree_insert(self, 9);
    btree_insert(self, 11);
    btree_insert(self, 13);
    btree_insert(self, 15);
    btree_insert(self, 16);
    btree_insert(self, 21);
    btree_insert(self, 23);
    btree_insert(self, 25);
    btree_insert(self, 32);
    btree_insert(self, 35);
    btree_insert(self, 38);
    btree_insert(self, 41);
    btree_insert(self, 45);
    btree_insert(self, 46);

    btree_print(self, self->root, 0);

    printf("\n");

    btree_insert(self, 16);

    btree_print(self, self->root, 0);
    return EXIT_SUCCESS;
}