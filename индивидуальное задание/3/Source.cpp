#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <queue>
#include <locale.h>

#define MAX_N 100
#define UNVISITED -1

// Эталонные значения, если параметр не указан
#define DEFAULT_WEIGHTED true
#define DEFAULT_DIRECTED false
#define DEFAULT_N 6
#define DEFAULT_EDGE_PERCENT 50
#define DEFAULT_MAX_WEIGHT 9

// Разбор целого числа из параметра командной строки, диапазон [lo, hi]
bool parseInt(const char* text, int lo, int hi, int& value)
{
    char* end;
    long v = strtol(text, &end, 10);

    if (*text == '\0' || *end != '\0' || v < lo || v > hi) {
        return false;
    }

    value = (int)v;
    return true;
}

void printUsage(const char* programName)
{
    printf("Использование:\n");
    printf("  %s [<тип> [<ориентация> [<вершин> [<вероятность> [<макс. вес>]]]]]\n\n", programName);
    printf("  <тип>          weighted   - взвешенный граф (по умолчанию)\n");
    printf("                 unweighted - невзвешенный граф\n");
    printf("  <ориентация>   directed   - ориентированный граф\n");
    printf("                 undirected - неориентированный граф (по умолчанию)\n");
    printf("  <вершин>       количество вершин, 1-%d (по умолчанию %d)\n", MAX_N, DEFAULT_N);
    printf("  <вероятность>  вероятность ребра в процентах, 0-100 (по умолчанию %d)\n", DEFAULT_EDGE_PERCENT);
    printf("  <макс. вес>    максимальный вес ребра, 1-99 (по умолчанию %d);\n", DEFAULT_MAX_WEIGHT);
    printf("                 используется только для взвешенного графа\n\n");
    printf("Параметры указываются по порядку: пропустить можно только последние.\n");
    printf("Примеры:\n");
    printf("  %s weighted undirected 6 50 9\n", programName);
    printf("  %s unweighted directed 6 50\n", programName);
    printf("  %s                      (все параметры по умолчанию)\n", programName);
}

void generateGraph(int graph[MAX_N][MAX_N], int n, int edgePercent,
    bool directed, bool weighted, int maxWeight)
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
                int weight = weighted ? 1 + rand() % maxWeight : 1;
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

    // Сначала всё по умолчанию, затем заменяем тем, что указал пользователь
    bool weighted = DEFAULT_WEIGHTED;
    bool directed = DEFAULT_DIRECTED;
    int n = DEFAULT_N;
    int edgePercent = DEFAULT_EDGE_PERCENT;
    int maxWeight = DEFAULT_MAX_WEIGHT;

    if (argc > 6) {
        printf("Ошибка: слишком много параметров.\n\n");
        printUsage(argv[0]);
        return 1;
    }

    if (argc > 1) {
        if (strcmp(argv[1], "weighted") == 0) {
            weighted = true;
        }
        else if (strcmp(argv[1], "unweighted") == 0) {
            weighted = false;
        }
        else {
            printf("Ошибка: неизвестный тип графа \"%s\".\n\n", argv[1]);
            printUsage(argv[0]);
            return 1;
        }
    }

    if (argc > 2) {
        if (strcmp(argv[2], "directed") == 0) {
            directed = true;
        }
        else if (strcmp(argv[2], "undirected") == 0) {
            directed = false;
        }
        else {
            printf("Ошибка: неизвестная ориентация графа \"%s\".\n\n", argv[2]);
            printUsage(argv[0]);
            return 1;
        }
    }

    if (argc > 3 && !parseInt(argv[3], 1, MAX_N, n)) {
        printf("Ошибка: количество вершин должно быть целым числом от 1 до %d.\n\n", MAX_N);
        printUsage(argv[0]);
        return 1;
    }

    if (argc > 4 && !parseInt(argv[4], 0, 100, edgePercent)) {
        printf("Ошибка: вероятность должна быть целым числом от 0 до 100.\n\n");
        printUsage(argv[0]);
        return 1;
    }

    if (argc > 5 && !parseInt(argv[5], 1, 99, maxWeight)) {
        printf("Ошибка: максимальный вес должен быть целым числом от 1 до 99.\n\n");
        printUsage(argv[0]);
        return 1;
    }

    // В невзвешенном графе вес каждого ребра равен 1
    if (!weighted) {
        maxWeight = 1;
    }

    static int graph[MAX_N][MAX_N];

    generateGraph(graph, n, edgePercent, directed, weighted, maxWeight);

    const char* title;
    if (directed) {
        title = weighted ? "Ориентированный взвешенный граф"
            : "Ориентированный невзвешенный граф";
    }
    else {
        title = weighted ? "Неориентированный взвешенный граф"
            : "Неориентированный невзвешенный граф";
    }

    printf("Параметры: %s, вершин: %d, вероятность ребра: %d%%", title, n, edgePercent);
    if (weighted) {
        printf(", макс. вес: %d", maxWeight);
    }
    printf("\n");

    analyzeGraph(graph, n, title);

    return 0;
}
