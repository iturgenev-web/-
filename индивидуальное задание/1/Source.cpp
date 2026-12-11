#include <iostream>
#include <queue>
#include <cstdlib>
#include <ctime>
#include <locale.h>
#include <cstdio>

using namespace std;

const int MAX_N = 100;      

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

void generateGraph(int graph[MAX_N][MAX_N], int n, int edgePercent, int maxWeight)
{
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            graph[i][j] = 0;
        }
    }

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (rand() % 100 < edgePercent) {
                int weight = 1 + rand() % maxWeight;
                graph[i][j] = weight;
                graph[j][i] = weight;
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

void breadthFirstDistances(const int graph[MAX_N][MAX_N], int n, int start,
    int dist[MAX_N], bool printOrder)
{
    queue<int> q;

    for (int i = 0; i < n; ++i) {
        dist[i] = -1;
    }

    dist[start] = 0;
    q.push(start);

    if (printOrder) {
        printf("Порядок обхода: ");
    }

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        if (printOrder) {
            printf("%d ", v + 1);
        }

        for (int i = 0; i < n; ++i) {
            if (graph[v][i] > 0 && dist[i] == -1) {
                dist[i] = dist[v] + graph[v][i];
                q.push(i);
            }
        }
    }

    if (printOrder) {
        printf("\n");
    }
}

void printDistanceMatrix(const int graph[MAX_N][MAX_N], int n)
{
    static int distances[MAX_N][MAX_N];

    for (int i = 0; i < n; ++i) {
        breadthFirstDistances(graph, n, i, distances[i], false);
    }

    printf("\nМатрица расстояний:\n    ");
    for (int j = 0; j < n; ++j) {
        printf("%5d", j + 1);
    }
    printf("\n");

    for (int i = 0; i < n; ++i) {
        printf("%4d", i + 1);

        for (int j = 0; j < n; ++j) {
            if (distances[i][j] == -1) {
                printf("%5s", "INF");
            }
            else {
                printf("%5d", distances[i][j]);
            }
        }
        printf("\n");
    }
}

int main()
{
    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    static int graph[MAX_N][MAX_N];
    int dist[MAX_N];

    int n = readInt("Введите количество вершин (1-100): ", 1, MAX_N);
    int edgePercent = readInt("Введите вероятность появления ребра (0-100%): ", 0, 100);
    int maxWeight = readInt("Введите максимальный вес ребра (1-99): ", 1, 99);

    generateGraph(graph, n, edgePercent, maxWeight);
    printGraph(graph, n);

    printDistanceMatrix(graph, n);

    char prompt[100];
    sprintf(prompt, "\nВведите вершину, от которой искать расстояния: ");
    int start = readInt(prompt, 1, n) - 1;

    printf("\nОбход из вершины %d\n", start + 1);

    breadthFirstDistances(graph, n, start, dist, true);

    printf("Расстояния:\n");
    for (int i = 0; i < n; ++i) {
        if (dist[i] == -1) {
            printf("до вершины %d: недостижима\n", i + 1);
        }
        else {
            printf("до вершины %d: %d\n", i + 1, dist[i]);
        }
    }

    return 0;
}
