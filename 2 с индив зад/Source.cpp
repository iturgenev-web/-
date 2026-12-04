#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <queue>
#include <locale.h>

using namespace std;

struct Node
{
    int v;
    Node* next;
};

void GenerateGraph(int** G, int n, int p)
{
    for (int i = 0; i < n; i++)
    {
        G[i][i] = 0;

        for (int j = i + 1; j < n; j++)
        {
            G[i][j] = rand() % 100 < p;
            G[j][i] = G[i][j];
        }
    }
}

void PrintGraph(int** G, int n)
{
    printf("\nМатрица смежности:\n");

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            printf("%d ", G[i][j]);

        printf("\n");
    }
}

void CreateList(int** G, Node** L, int n)
{
    for (int i = 0; i < n; i++)
    {
        L[i] = NULL;

        for (int j = n - 1; j >= 0; j--)
        {
            if (G[i][j] == 1)
            {
                Node* t = (Node*)malloc(sizeof(Node));

                t->v = j;
                t->next = L[i];
                L[i] = t;
            }
        }
    }
}

void PrintList(Node** L, int n)
{
    printf("\nСписки смежности:\n");

    for (int i = 0; i < n; i++)
    {
        printf("%d: ", i + 1);

        Node* t = L[i];

        while (t != NULL)
        {
            printf("%d ", t->v + 1);
            t = t->next;
        }

        printf("\n");
    }
}

void BFSD(int** G, int n, int v, int* DIST)
{
    queue<int> Q;

    Q.push(v);
    DIST[v] = 0;

    while (!Q.empty())
    {
        v = Q.front();
        Q.pop();

        for (int i = 0; i < n; i++)
        {
            if (G[v][i] == 1 && DIST[i] == -1)
            {
                DIST[i] = DIST[v] + 1;
                Q.push(i);
            }
        }
    }
}

void BFSDList(Node** L, int v, int* DIST)
{
    queue<int> Q;

    Q.push(v);
    DIST[v] = 0;

    while (!Q.empty())
    {
        v = Q.front();
        Q.pop();

        Node* t = L[v];

        while (t != NULL)
        {
            int i = t->v;

            if (DIST[i] == -1)
            {
                DIST[i] = DIST[v] + 1;
                Q.push(i);
            }

            t = t->next;
        }
    }
}

void DFSD(int** G, int n, int v, int* DIST)
{
    for (int i = 0; i < n; i++)
    {
        if (G[v][i] == 1)
        {
            if (DIST[i] == -1 ||
                DIST[i] > DIST[v] + 1)
            {
                DIST[i] = DIST[v] + 1;

                DFSD(G, n, i, DIST);
            }
        }
    }
}



void DFSDList(Node** L, int v, int* DIST)
{
    Node* t = L[v];

    while (t != NULL)
    {
        int i = t->v;

        if (DIST[i] == -1 ||
            DIST[i] > DIST[v] + 1)
        {
            DIST[i] = DIST[v] + 1;

            DFSDList(L, i, DIST);
        }

        t = t->next;
    }
}

void InitDist(int* DIST, int n)
{
    for (int i = 0; i < n; i++)
        DIST[i] = -1;
}

void PrintDist(int* DIST, int n)
{
    printf("\nРасстояния:\n");

    for (int i = 0; i < n; i++)
        printf("До вершины %d: %d\n", i + 1, DIST[i]);
}

void DistMatrixBFSD(int** G, int n, int** DISTANCE) {
    for (int i = 0; i < n; i++) {
        InitDist(DISTANCE[i], n);
        BFSD(G, n, i, DISTANCE[i]);
    }
}

void DistMatrixDFSD(int** G, int n, int** DISTANCE) {
    for (int i = 0; i < n; i++) {
        InitDist(DISTANCE[i], n);
        DISTANCE[i][i] = 0;
        DFSD(G, n, i, DISTANCE[i]);
    }
}

void PrintDistance(int** DISTANCE, int n) {
    printf("\nМатрицы расстояний:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%3d ", DISTANCE[i][j]);
        }
        printf("\n");
    }
}

int main()
{
    setlocale(LC_ALL, "Russian");
    srand(time(NULL));

    int n, p, v;
    clock_t start, end;

    printf("Введите количество вершин: ");
    scanf("%d", &n);

    printf("Введите вероятность ребра (0-100): ");
    scanf("%d", &p);

    int** G = (int**)malloc(n * sizeof(int*));

    for (int i = 0; i < n; i++)
        G[i] = (int*)malloc(n * sizeof(int));

    Node** L = (Node**)malloc(n * sizeof(Node*));
    int* DIST = (int*)malloc(n * sizeof(int));
    int** DISTANCE = (int**)malloc(n * sizeof(int));

    for (int i = 0; i < n; i++)
        DISTANCE[i] = (int*)malloc(n * sizeof(int));

    GenerateGraph(G, n, p);
    PrintGraph(G, n);

    CreateList(G, L, n);
    PrintList(L, n);

    printf("\nВведите исходную вершину: ");
    scanf("%d", &v);

    v--;



    InitDist(DIST, n);
    DIST[v] = 0;
    BFSD(G, n, v, DIST);

    printf("\nBFS для матрицы смежности:\n");
    PrintDist(DIST, n);

    InitDist(DIST, n);
    DIST[v] = 0;
    BFSDList(L, v, DIST);
    printf("\nМатрица расстояний для BFS:\n");
    DistMatrixBFSD(G, n, DISTANCE);
    PrintDistance(DISTANCE, n);
    printf("\nBFS для списков смежности:\n");
    PrintDist(DIST, n);

    InitDist(DIST, n);
    DIST[v] = 0;

    printf("\nDFS для матрицы смежности:\n");

    DFSD(G, n, v, DIST);

    PrintDist(DIST, n);

    InitDist(DIST, n);
    DIST[v] = 0;
    DFSDList(L, v, DIST);
    printf("\nМатрица расстояний для DFS:\n");
    DistMatrixDFSD(G, n, DISTANCE);
    PrintDistance(DISTANCE, n);
    printf("\nDFS для списков смежности:\n");;
    PrintDist(DIST, n);

    int repeat;

    if (n <= 10)
        repeat = 100000;
    else if (n <= 100)
        repeat = 1000;
    else if (n <= 500)
        repeat = 100;
    else
        repeat = 10;

    printf("\nВремя работы алгоритмов:\n");

    start = clock();

    for (int i = 0; i < repeat; i++)
    {
        InitDist(DIST, n);
        BFSD(G, n, v, DIST);
    }

    end = clock();

    printf("BFS (матрица): %.9f мс\n",
        (double)(end - start) * 1000 / CLOCKS_PER_SEC / repeat);

    // BFS для списков
    start = clock();

    for (int i = 0; i < repeat; i++)
    {
        InitDist(DIST, n);
        BFSDList(L, v, DIST);
    }

    end = clock();

    printf("BFS (списки): %.9f мс\n",
        (double)(end - start) * 1000 / CLOCKS_PER_SEC / repeat);

    // DFS для матрицы
    start = clock();

    for (int i = 0; i < repeat; i++)
    {
        InitDist(DIST, n);
        DIST[v] = 0;
        DFSD(G, n, v, DIST);
    }

    end = clock();

    printf("DFS (матрица): %.9f мс\n",
        (double)(end - start) * 1000 / CLOCKS_PER_SEC / repeat);

    // DFS для списков
    start = clock();

    for (int i = 0; i < repeat; i++)
    {
        InitDist(DIST, n);
        DIST[v] = 0;
        DFSDList(L, v, DIST);
    }

    end = clock();

    printf("DFS (списки): %.9f мс\n",
        (double)(end - start) * 1000 / CLOCKS_PER_SEC / repeat);


    free(G);
    free(L);
    free(DIST);

    return 0;
}
