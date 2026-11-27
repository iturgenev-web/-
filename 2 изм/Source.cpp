#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <queue>

struct node {
    int inf;
    struct node* next;
};

struct node* head = NULL;
struct node* last = NULL;

void enqueue(int val) {
    struct node* p = (struct node*)malloc(sizeof(struct node));
    p->inf = val;
    p->next = NULL;

    if (head == NULL) {
        head = p;
        last = p;
    }
    else {
        last->next = p;
        last = p;
    }
}

int dequeue() {
    if (head == NULL) {
        return -1;
    }
    struct node* p = head;
    int val = p->inf;

    head = head->next;
    if (head == NULL) {
        last = NULL;
    }

    free(p);
    return val;
}

int** generateGraph(int n, int p) {
    int** g = (int**)calloc(n, sizeof(int*));
    for (int i = 0; i < n; i++) {
        g[i] = (int*)calloc(n, sizeof(int));
    }

    for (int i = 0; i < n; i++) {
        g[i][i] = 0;
        for (int j = i + 1; j < n; j++) {
            if (rand() % 100 < p) {
                g[i][j] = g[j][i] = 1;
            }
        }
    }
    return g;
}

int bfsStandard(int** g, int n) {
    int* visited = (int*)calloc(n, sizeof(int));
    std::queue<int> q;
    int checksum = 0;

    for (int start = 0; start < n; start++) {
        if (visited[start]) continue;

        visited[start] = 1;
        q.push(start);

        while (!q.empty()) {
            int current = q.front();
            q.pop();
            checksum += current;

            for (int v = 0; v < n; v++) {
                if (g[current][v] == 1 && !visited[v]) {
                    visited[v] = 1;
                    q.push(v);
                }
            }
        }
    }

    free(visited);
    return checksum;
}

int bfsList(int** g, int n) {
    int* visited = (int*)calloc(n, sizeof(int));
    int checksum = 0;

    for (int start = 0; start < n; start++) {
        if (visited[start]) continue;

        visited[start] = 1;
        enqueue(start);

        while (head != NULL) {
            int current = dequeue();
            checksum += current;

            for (int v = 0; v < n; v++) {
                if (g[current][v] == 1 && !visited[v]) {
                    visited[v] = 1;
                    enqueue(v);
                }
            }
        }
    }

    free(visited);
    return checksum;
}

int main(void) {
    setlocale(LC_ALL, "Russian");
    int p;

    printf("Введите вероятность появления ребра в процентах (0-100): ");
    scanf("%d", &p);
    srand(time(NULL));

    printf("\nСравнение BFS: queue и очередь из ЛР №3\n");
    printf("Вероятность ребра: %d%%\n\n", p);
    printf("%-10s%-12s%-20s%s\n", "N", "Повторы", "queue (ms)", "Очередь ЛР3 (ms)");

    const int sizes[] = { 100, 500, 1000, 2000, 5000 };
    const int repeats[] = { 1000, 200, 50, 20, 5 };

    for (int k = 0; k < 5; k++) {
        int n = sizes[k];
        int rep = repeats[k];
        int** g = generateGraph(n, p);

        clock_t t1 = clock();
        for (int r = 0; r < rep; r++) {
            volatile int sink = bfsStandard(g, n);
            (void)sink;
        }
        double avgStandard = ((double)(clock() - t1) / CLOCKS_PER_SEC) * 1000.0 / rep;

        clock_t t2 = clock();
        for (int r = 0; r < rep; r++) {
            volatile int sink = bfsList(g, n);
            (void)sink;
        }
        double avgList = ((double)(clock() - t2) / CLOCKS_PER_SEC) * 1000.0 / rep;

        printf("%-10d%-12d%-20.4f%.4f\n", n, rep, avgStandard, avgList);

        for (int i = 0; i < n; i++) free(g[i]);
        free(g);
    }

    return 0;
}