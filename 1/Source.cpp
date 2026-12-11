#include <iostream>
#include <queue>
#include <cstdlib>
#include <ctime>
#include <locale.h>
#include <cstdio>

using namespace std;

const int MAX_N = 100;      
const int MAX_WEIGHT = 9;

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

void generateGraph(int graph[MAX_N][MAX_N], int n, int edgePercent)
{
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            graph[i][j] = 0;
        }
    }

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (rand() % 100 < edgePercent) {
                int weight = 1 + rand() % MAX_WEIGHT;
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

void breadthFirstDistances(const int graph[MAX_N][MAX_N], int n, int start, int dist[MAX_N])
{
    queue<int> q;

    for (int i = 0; i < n; ++i) {
        dist[i] = -1;
    }

    dist[start] = 0;
    q.push(start);

    printf("Порядок обхода: ");

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        printf("%d ", v + 1);

        for (int i = 0; i < n; ++i) {
            if (graph[v][i] > 0 && dist[i] == -1) {
                dist[i] = dist[v] + graph[v][i];
                q.push(i);
            }
        }
    }

    printf("\n");
}

int main()
{
    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    int graph[MAX_N][MAX_N];
    int dist[MAX_N];

    int n = readInt("Введите количество вершин (1-100): ", 1, MAX_N);
    int edgePercent = readInt("Введите вероятность появления ребра (0-100%): ", 0, 100);

    generateGraph(graph, n, edgePercent);
    printGraph(graph, n);

    for (int start = 0; start < n; ++start) {
        printf("\nОбход из вершины %d\n", start + 1);

        breadthFirstDistances(graph, n, start, dist);

        printf("Расстояния:\n");
        for (int i = 0; i < n; ++i) {
            if (dist[i] == -1) {
                printf("до вершины %d: недостижима\n", i + 1);
            }
            else {
                printf("до вершины %d: %d\n", i + 1, dist[i]);
            }
        }
    }

    return 0;
}
