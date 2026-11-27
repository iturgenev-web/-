#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <queue>

typedef struct Node {
    int v;
    struct Node* next;
} Node;

int** generateGraph(int n, int p) {
    int** G = (int**)calloc(n, sizeof(int*));
    for (int i = 0; i < n; i++) {
        G[i] = (int*)calloc(n, sizeof(int));
    }
    for (int i = 0; i < n; i++) {
        G[i][i] = 0;
        for (int j = i + 1; j < n; j++) {
            if (rand() % 100 < p) {
                G[i][j] = G[j][i] = 1;
            }
            else {
                G[i][j] = G[j][i] = 0;
            }
        }
    }
    return G;
}

void printMatrix(int** G, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", G[i][j]);
        }
        printf("\n");
    }
}

// Алгоритм BFS(v) для матрицы смежности
void bfs(int** G, int n, int start, int* NUM) {
    std::queue<int> Q;

    Q.push(start);
    NUM[start] = 1;

    while (!Q.empty()) {
        int v = Q.front();
        Q.pop();
        printf("%d ", v);

        for (int i = 0; i < n; i++) {
            if (G[v][i] == 1 && NUM[i] == 0) {
                Q.push(i);
                NUM[i] = 1;
            }
        }
    }
}

int isIsolated(int** G, int n, int v) {
    for (int i = 0; i < n; i++) {
        if (G[v][i] != 0) {
            return 0;
        }
    }
    return 1;
}

void posh(int** G, int n, int start) {
    int* NUM = (int*)calloc(n, sizeof(int));

    printf("Обход матрицы в ширину: ");
    bfs(G, n, start, NUM);
    for (int v = 0; v < n; v++) {
        if (NUM[v] == 0) {
            bfs(G, n, v, NUM);
        }
    }

    printf("\n");
    free(NUM);
}

// Алгоритм BFS(v) для списков смежности
void bfslist(Node** adj, int start, int* NUM) {
    std::queue<int> Q;

    Q.push(start);
    NUM[start] = 1;

    while (!Q.empty()) {
        int v = Q.front();
        Q.pop();
        printf("%d ", v);

        for (Node* cur = adj[v]; cur != NULL; cur = cur->next) {
            int i = cur->v;
            if (NUM[i] == 0) {
                Q.push(i);
                NUM[i] = 1;
            }
        }
    }
}


void poshList(Node** adj, int n, int start) {
    int* NUM = (int*)calloc(n, sizeof(int));
    printf("Обход списка смежности в ширину: ");
    bfslist(adj, start, NUM);
    for (int v = 0; v < n; v++) {
        if (NUM[v] == 0) {
            bfslist(adj, v, NUM);
        }
    }

    printf("\n");
    free(NUM);
}

void freeGraph(int** G, int n) {
    for (int i = 0; i < n; i++) {
        free(G[i]);
    }
    free(G);
}

int main(void) {
    setlocale(LC_ALL, "Russian");
    int n, percent;

    printf("Введите количество вершин: ");
    scanf("%d", &n);

    printf("Введите вероятность ребра в процентах (0-100): ");
    scanf("%d", &percent);

    srand(time(NULL));

    int** graph = generateGraph(n, percent);
    printMatrix(graph, n);

    Node** adj = (Node**)malloc(n * sizeof(Node*));
    for (int i = 0; i < n; i++) {
        adj[i] = NULL;
        for (int j = n - 1; j >= 0; j--) {
            if (graph[i][j] == 1) {
                Node* node = (Node*)malloc(sizeof(Node));
                node->v = j;
                node->next = adj[i];
                adj[i] = node;
            }
        }
    }

    printf("\nСписки смежности:\n");
    for (int i = 0; i < n; i++) {
        printf("%d: ", i);
        for (Node* cur = adj[i]; cur != NULL; cur = cur->next) {
            printf("%d -> ", cur->v);
        }
        printf("NULL\n");
    }
    int start;
do {
    printf("Введите стартовую вершину:");
    scanf("%d", &start);
    if (start < 0 || start >= n) {
        printf("Такой вершины нет, выберите другую.\n");
    }
    else if (isIsolated(graph, n, start)) {
        printf("Нельзя выбрать эту вершину, выберите другую.\n");
    }
    else {
        break;
    }
} while (1);
    posh(graph, n, start);
    poshList(adj, n, start);

    for (int i = 0; i < n; i++) {
        Node* cur = adj[i];
        while (cur != NULL) {
            Node* next = cur->next;
            free(cur);
            cur = next;
        }
    }
    free(adj);
    freeGraph(graph, n);

    return 0;
}