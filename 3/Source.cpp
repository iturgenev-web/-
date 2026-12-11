#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <queue>
#include <locale.h>

#define MAX_N 100
#define MAX_WEIGHT 9
#define UNVISITED -1

// Ввод целого числа в диапазоне [lo, hi]
int readInt(const char* prompt, int lo, int hi)
{
    int value;
    while (true) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1 && value >= lo && value <= hi) {
            return value;
        }
        printf("Ошибка: введите целое число от %d до %d.\n", lo, hi);
        // очистка буфера ввода
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
    }
}

void printUsage(const char* programName)
{
    printf("Использование: %s <тип> <ориентация>\n", programName);
    printf("  <тип>         weighted   - взвешенный граф\n");
    printf("                unweighted - невзвешенный граф\n");
    printf("  <ориентация>  directed   - ориентированный граф\n");
    printf("                undirected - неориентированный граф\n");
    printf("Пример: %s weighted undirected\n", programName);
}

void generateGraph(int graph[MAX_N][MAX_N], int n, int edgePercent,
    bool directed, bool weighted)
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
                // В невзвешенном графе вес каждого ребра равен 1
                int weight = weighted ? 1 + rand() % MAX_WEIGHT : 1;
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

// Поиск расстояний с использованием std::queue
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

int main(int argc, char* argv[])
{
    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    // Проверка количества параметров командной строки
    if (argc != 3) {
        printf("Ошибка: нужно указать два параметра.\n");
        printUsage(argv[0]);
        return 1;
    }

    bool weighted;
    bool directed;

    if (strcmp(argv[1], "weighted") == 0) {
        weighted = true;
    }
    else if (strcmp(argv[1], "unweighted") == 0) {
        weighted = false;
    }
    else {
        printf("Ошибка: неизвестный тип графа \"%s\".\n", argv[1]);
        printUsage(argv[0]);
        return 1;
    }

    if (strcmp(argv[2], "directed") == 0) {
        directed = true;
    }
    else if (strcmp(argv[2], "undirected") == 0) {
        directed = false;
    }
    else {
        printf("Ошибка: неизвестная ориентация графа \"%s\".\n", argv[2]);
        printUsage(argv[0]);
        return 1;
    }

    static int graph[MAX_N][MAX_N];

    int n = readInt("Введите количество вершин (1-100): ", 1, MAX_N);
    int edgePercent = readInt("Введите вероятность появления ребра (0-100%): ", 0, 100);

    generateGraph(graph, n, edgePercent, directed, weighted);

    const char* title;
    if (directed) {
        title = weighted ? "Ориентированный взвешенный граф"
            : "Ориентированный невзвешенный граф";
    }
    else {
        title = weighted ? "Неориентированный взвешенный граф"
            : "Неориентированный невзвешенный граф";
    }

    analyzeGraph(graph, n, title);

    return 0;
}
