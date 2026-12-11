#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <queue>
#include <locale.h>

#define MAX_N 100
#define UNVISITED -1

int readInt(const char* prompt, int lo, int hi)
{
    int value;
    while (true) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1 && value >= lo && value <= hi) {
            return value;
        }
        printf("Ошибка: введите целое число от %d до %d.\n", lo, hi);
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
    }
}

void generateGraph(int graph[MAX_N][MAX_N], int n, int edgePercent,
    bool directed, int maxWeight)
{
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            graph[i][j] = 0;
        }
    }

    for (int i = 0; i < n; ++i) {
        int firstJ = directed ? 0 : i + 1;

        for (int j = firstJ; j < n; ++j) {
            if (i == j) {
                continue;
            }

            if (rand() % 100 < edgePercent) {
                int weight = 1 + rand() % maxWeight;
                graph[i][j] = weight;

                if (!directed) {
                    graph[j][i] = weight;
                }
            }
        }
    }
}
void printGraph(const int graph[MAX_N][MAX_N], int n)
{
    printf("Матрица смежности:\n");

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            printf("%4d", graph[i][j]);
        }
        printf("\n");
    }
}
void findDistances(const int graph[MAX_N][MAX_N], int n, int start, int dist[MAX_N])
{
    std::queue<int> q;

    for (int i = 0; i < n; ++i) {
        dist[i] = UNVISITED;
    }

    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        for (int i = 0; i < n; ++i) {
            if (graph[v][i] > 0 && dist[i] == UNVISITED) {
                dist[i] = dist[v] + graph[v][i];
                q.push(i);
            }
        }
    }
}
void analyzeGraph(const int graph[MAX_N][MAX_N], int n, const char* title)
{
    int distances[MAX_N][MAX_N];
    int eccentricity[MAX_N];
    bool hasUnreachable = false;

    printf("\n %s \n", title);
    printGraph(graph, n);

    for (int i = 0; i < n; ++i) {
        findDistances(graph, n, i, distances[i]);
    }

    printf("\nМатрица расстояний:\n    ");
    for (int j = 0; j < n; ++j) {
        printf("%7d", j + 1);
    }
    printf("\n");

    for (int i = 0; i < n; ++i) {
        printf("%4d", i + 1);

        for (int j = 0; j < n; ++j) {
            if (distances[i][j] == UNVISITED) {
                printf("%7s", "INF");
                hasUnreachable = true;
            }
            else {
                printf("%7d", distances[i][j]);
            }
        }
        printf("\n");
    }

    if (hasUnreachable) {
        printf("\nЕсть недостижимые вершины.\n");
        printf("Радиус и диаметр такого графа не определяются.\n");
        return;
    }

    for (int i = 0; i < n; ++i) {
        eccentricity[i] = distances[i][0];

        for (int j = 1; j < n; ++j) {
            if (distances[i][j] > eccentricity[i]) {
                eccentricity[i] = distances[i][j];
            }
        }
    }

    int radius = eccentricity[0];
    int diameter = eccentricity[0];

    for (int i = 1; i < n; ++i) {
        if (eccentricity[i] < radius) {
            radius = eccentricity[i];
        }
        if (eccentricity[i] > diameter) {
            diameter = eccentricity[i];
        }
    }

    printf("\nЭксцентриситеты вершин:\n");
    for (int i = 0; i < n; ++i) {
        printf("e(%d) = %d\n", i + 1, eccentricity[i]);
    }

    printf("Радиус графа: %d\n", radius);
    printf("Диаметр графа: %d\n", diameter);

    printf("Центральные вершины: ");
    for (int i = 0; i < n; ++i) {
        if (eccentricity[i] == radius) {
            printf("%d ", i + 1);
        }
    }

    printf("\nПериферийные вершины: ");
    for (int i = 0; i < n; ++i) {
        if (eccentricity[i] == diameter) {
            printf("%d ", i + 1);
        }
    }
    printf("\n");
}

int main()
{
    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    int undirectedGraph[MAX_N][MAX_N];
    int directedGraph[MAX_N][MAX_N];

    int n = readInt("Введите количество вершин (1-100): ", 1, MAX_N);
    int edgePercent = readInt("Введите вероятность появления ребра (0-100%): ", 0, 100);
    bool weighted = readInt("Тип графа (1 - взвешенный, 2 - невзвешенный): ", 1, 2) == 1;
    
    int maxWeight = 1;
    if (weighted) {
        maxWeight = readInt("Введите максимальный вес ребра (1-99): ", 1, 99);
    }
    generateGraph(undirectedGraph, n, edgePercent, false, maxWeight);
    generateGraph(directedGraph, n, edgePercent, true, maxWeight);

    analyzeGraph(undirectedGraph, n,
        weighted ? "Неориентированный взвешенный граф"
        : "Неориентированный невзвешенный граф");
    analyzeGraph(directedGraph, n,
        weighted ? "Ориентированный взвешенный граф"
        : "Ориентированный невзвешенный граф");

    return 0;
}
