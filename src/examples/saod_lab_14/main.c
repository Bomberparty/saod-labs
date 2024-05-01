#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100

int adj_matrix[MAX_VERTICES][MAX_VERTICES];
int num_vertices = 0;

struct adj_list_node
{
    int vertex;
    struct adj_list_node *next;
};

struct adj_list
{
    struct adj_list_node *head;
};

struct adj_list *adj_lists[MAX_VERTICES];

void add_edge(int u, int v)
{
    adj_matrix[u][v] = adj_matrix[v][u] = 1;
}

void remove_edge(int u, int v)
{
    adj_matrix[u][v] = adj_matrix[v][u] = 0;
}

void add_vertex()
{
    if (num_vertices >= MAX_VERTICES)
    {
        printf("Cannot add more vertices\n");
        return;
    }
    adj_lists[num_vertices] = (struct adj_list *)malloc(sizeof(struct adj_list));
    adj_lists[num_vertices]->head = NULL;
    for (int i = 0; i < num_vertices; i++)
    {
        adj_matrix[num_vertices][i] = adj_matrix[i][num_vertices] = 0;
    }
    num_vertices++;
}

void remove_vertex(int v)
{
    if (v >= num_vertices)
    {
        printf("Vertex %d does not exist\n", v);
        return;
    }
    for (int i = 0; i < num_vertices; i++)
    {
        remove_edge(v, i);
    }
    struct adj_list_node *cur = adj_lists[v]->head;
    while (cur != NULL)
    {
        struct adj_list_node *tmp = cur->next;
        free(cur);
        cur = tmp;
    }
    free(adj_lists[v]);
    for (int i = v; i < num_vertices - 1; i++)
    {
        adj_lists[i] = adj_lists[i + 1];
        for (int j = 0; j < num_vertices; j++)
        {
            adj_matrix[i][j] = adj_matrix[i + 1][j];
            adj_matrix[j][i] = adj_matrix[j][i + 1];
        }
    }
    num_vertices--;
}

void matrix_to_list()
{
    for (int i = 0; i < num_vertices; i++)
    {
        adj_lists[i]->head = NULL;
        for (int j = 0; j < num_vertices; j++)
        {
            if (adj_matrix[i][j] == 1)
            {
                struct adj_list_node *new_node = (struct adj_list_node *)malloc(sizeof(struct adj_list_node));
                new_node->vertex = j;
                new_node->next = adj_lists[i]->head;
                adj_lists[i]->head = new_node;
            }
        }
    }
}

void list_to_matrix()
{
    for (int i = 0; i < num_vertices; i++)
    {
        for (int j = 0; j < num_vertices; j++)
        {
            adj_matrix[i][j] = 0;
        }
    }
    for (int i = 0; i < num_vertices; i++)
    {
        struct adj_list_node *cur = adj_lists[i]->head;
        while (cur != NULL)
        {
            adj_matrix[i][cur->vertex] = 1;
            cur = cur->next;
        }
    }
}

void print_matrix()
{
    printf("Adjacency Matrix:\n");
    for (int i = 0; i < num_vertices; i++)
    {
        for (int j = 0; j < num_vertices; j++)
        {
            printf("%d ", adj_matrix[i][j]);
        }
        printf("\n");
    }
}

void print_lists()
{
    printf("Adjacency Lists:\n");
    for (int i = 0; i < num_vertices; i++)
    {
        printf("%d: ", i);
        struct adj_list_node *cur = adj_lists[i]->head;
        while (cur != NULL)
        {
            printf("%d ", cur->vertex);
            cur = cur->next;
        }
        printf("\n");
    }
}

void dfs(int start, int visited[])
{
    visited[start] = 1;
    printf("%d ", start);
    struct adj_list_node *cur = adj_lists[start]->head;
    while (cur != NULL)
    {
        if (!visited[cur->vertex])
        {
            dfs(cur->vertex, visited);
        }
        cur = cur->next;
    }
}

void bfs(int start)
{
    int visited[MAX_VERTICES] = {0};
    int queue[MAX_VERTICES];
    int front = 0, rear = 0;
    visited[start] = 1;
    queue[rear++] = start;
    while (front != rear)
    {
        int cur = queue[front++];
        printf("%d ", cur);
        struct adj_list_node *node = adj_lists[cur]->head;
        while (node != NULL)
        {
            if (!visited[node->vertex])
            {
                visited[node->vertex] = 1;
                queue[rear++] = node->vertex;
            }
            node = node->next;
        }
    }
}

void graph_dialog_options()
{
    puts("Список доступных опций:");
    puts("\t1. Формирование матрицы смежности");
    puts("\t2. Преобразование матрицы смежности в список смежности");
    puts("\t3. Формирование списка смежности");
    puts("\t4. Преобразование списка смежности в матрицу смежности");
    puts("\t5. Добавление нового ребра");
    puts("\t6. Удаление заданного ребра");
    puts("\t7. Добавление новой вершины");
    puts("\t8. Удаление заданной вершины");
    puts("\t9. Обход графа в глубину");
    puts("\t10. Обход графа в ширину");
    puts("\t11. Выход");
}

void graph_dialog_mainloop()
{
    int opt, u, v, start;

    for (;;)
    {
        printf("\033[2J\033[H");
        graph_dialog_options();
        printf("Выберите предпочитаемую опцию: ");
        scanf("%d", &opt);

        switch (opt)
        {
        case 1:
            printf("\033[2J\033[H");
            printf("Введите число вершин: ");
            scanf("%d", &num_vertices);
            for (int i = 0; i < num_vertices; i++)
            {
                adj_lists[i] = (struct adj_list *)malloc(sizeof(struct adj_list));
                adj_lists[i]->head = NULL;
            }
            printf("Введите ребра в формате 'u v' (0 <= u, v < %d):\n", num_vertices);
            while (1)
            {
                scanf("%d %d", &u, &v);
                if (u < 0 || u >= num_vertices || v < 0 || v >= num_vertices)
                {
                    break;
                }
                add_edge(u, v);
            }
            print_matrix();
            break;
        case 2:
            printf("\033[2J\033[H");
            matrix_to_list();
            print_lists();
            break;
        case 3:
            printf("\033[2J\033[H");
            printf("Введите число вершин: ");
            scanf("%d", &num_vertices);
            for (int i = 0; i < num_vertices; i++)
            {
                adj_lists[i] = (struct adj_list *)malloc(sizeof(struct adj_list));
                adj_lists[i]->head = NULL;
            }
            printf("Введите список смежных вершин для каждой вершины в формате 'u v1 v2 ...' (0 <= u, v < %d):\n",
                   num_vertices);
            for (int i = 0; i < num_vertices; i++)
            {
                int u, v;
                scanf("%d", &u);
                if (u < 0 || u >= num_vertices)
                {
                    break;
                }
                while (1)
                {
                    scanf("%d", &v);
                    if (v < 0 || v >= num_vertices)
                    {
                        break;
                    }
                    struct adj_list_node *new_node = (struct adj_list_node *)malloc(sizeof(struct adj_list_node));
                    new_node->vertex = v;
                    new_node->next = adj_lists[u]->head;
                    adj_lists[u]->head = new_node;
                }
            }
            print_lists();
            break;
        case 4:
            printf("\033[2J\033[H");
            list_to_matrix();
            print_matrix();
            break;
        case 5:
            printf("\033[2J\033[H");
            printf("Введите ребро для добавления в формате 'u v' (0 <= u, v < %d): ", num_vertices);
            scanf("%d %d", &u, &v);
            if (u < 0 || u >= num_vertices || v < 0 || v >= num_vertices)
            {
                printf("Неверные вершины\n");
            }
            else
            {
                add_edge(u, v);
                printf("Ребро (%d, %d) добавлено\n", u, v);
            }
            break;
        case 6:
            printf("\033[2J\033[H");
            printf("Введите ребро для удаления в формате 'u v' (0 <= u, v < %d): ", num_vertices);
            scanf("%d %d", &u, &v);
            if (u < 0 || u >= num_vertices || v < 0 || v >= num_vertices)
            {
                printf("Неверные вершины\n");
            }
            else if (adj_matrix[u][v] == 0)
            {
                printf("Ребро (%d, %d) не существует\n", u, v);
            }
            else
            {
                remove_edge(u, v);
                printf("Ребро (%d, %d) удалено\n", u, v);
            }
            break;
        case 7:
            printf("\033[2J\033[H");
            add_vertex();
            printf("Вершина %d добавлена\n", num_vertices - 1);
            break;
        case 8:
            printf("\033[2J\033[H");
            printf("Введите вершину для удаления (0 <= v < %d): ", num_vertices);
            scanf("%d", &u);
            if (u < 0 || u >= num_vertices)
            {
                printf("Неверная вершина\n");
            }
            else
            {
                remove_vertex(u);
                printf("Вершина %d удалена\n", u);
            }
            break;
        case 9:
            printf("\033[2J\033[H");
            printf("Введите стартовую вершину для обхода в глубину (0 <= v < %d): ", num_vertices);
            scanf("%d", &start);
            if (start < 0 || start >= num_vertices)
            {
                printf("Неверная вершина\n");
            }
            else
            {
                int visited[MAX_VERTICES] = {0};
                printf("Обход в глубину: ");
                dfs(start, visited);
                printf("\n");
            }
            break;
        case 10:
            printf("\033[2J\033[H");
            printf("Введите стартовую вершину для обхода в ширину (0 <= v < %d): ", num_vertices);
            scanf("%d", &start);
            if (start < 0 || start >= num_vertices)
            {
                printf("Неверная вершина\n");
            }
            else
            {
                printf("Обход в ширину: ");
                bfs(start);
                printf("\n");
            }
            break;
        case 11:
            return;
        default:
            printf("\033[2J\033[H");
            puts("Выбрана неверная опция!");
            break;
        }
        printf("\nНажмите клавишу Enter, чтобы продолжить...");
        while (getchar() != '\n')
            ;
    }
}

int main()
{
    graph_dialog_mainloop();
    return 0;
}
