#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <queue>
#include <chrono>

using namespace std;

typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

void addEdgeToList(Node** adjList, int u, int v) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) return;

    newNode->vertex = v;
    newNode->next = adjList[u];
    adjList[u] = newNode;
}

Node** matrixToAdjList(int** matrix, int n) {
    Node** adjList = (Node**)malloc(n * sizeof(Node*));
    if (!adjList) return NULL;

    for (int i = 0; i < n; i++) {
        adjList[i] = NULL;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (matrix[i][j] == 1) {
                addEdgeToList(adjList, i, j);
            }
        }
    }

    return adjList;
}

void printAdjList(Node** adjList, int n) {
    printf("\nСписки смежности:\n");

    for (int i = 0; i < n; i++) {
        printf("Вершина %d: ", i + 1);
        Node* curr = adjList[i];

        if (curr == NULL) {
            printf("нет связей");
        }

        while (curr != NULL) {
            printf("-> %d ", curr->vertex + 1);
            curr = curr->next;
        }

        printf("\n");
    }
}

void freeAdjList(Node** adjList, int n) {
    if (!adjList) return;

    for (int i = 0; i < n; i++) {
        Node* curr = adjList[i];

        while (curr != NULL) {
            Node* tmp = curr;
            curr = curr->next;
            free(tmp);
        }
    }

    free(adjList);
}

int** create_matrix(int n) {
    int** matrix = (int**)malloc(n * sizeof(int*));
    if (!matrix) return NULL;

    for (int i = 0; i < n; i++) {
        matrix[i] = (int*)malloc(n * sizeof(int));

        if (!matrix[i]) {
            for (int j = 0; j < i; j++) {
                free(matrix[j]);
            }
            free(matrix);
            return NULL;
        }
    }

    return matrix;
}

void free_matrix(int** matrix, int n) {
    if (matrix != NULL) {
        for (int i = 0; i < n; i++) {
            free(matrix[i]);
        }
        free(matrix);
    }
}

void generate_graph(int** matrix, int n, int p) {
    for (int i = 0; i < n; i++) {
        matrix[i][i] = 0;

        for (int j = i + 1; j < n; j++) {
            int val = (rand() % 100 < p) ? 1 : 0;
            matrix[i][j] = val;
            matrix[j][i] = val;
        }
    }
}

void print_matrix(int** matrix, int n) {
    printf("\nМатрица смежности G:\n");
    printf("    ");

    for (int j = 0; j < n; j++) {
        printf("%3d", j + 1);
    }

    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("%3d|", i + 1);

        for (int j = 0; j < n; j++) {
            printf("%3d", matrix[i][j]);
        }

        printf("\n");
    }
}

void reset_dist(int* DIST, int n, int start_v) {
    for (int i = 0; i < n; i++) {
        DIST[i] = -1;
    }

    DIST[start_v] = 0;
}

void print_dist(int* DIST, int n, int start_v) {
    printf("\nКратчайшие расстояния от вершины %d:\n", start_v + 1);

    for (int i = 0; i < n; i++) {
        if (DIST[i] == -1) {
            printf("До вершины %d: нет пути (-1)\n", i + 1);
        }
        else {
            printf("До вершины %d: %d\n", i + 1, DIST[i]);
        }
    }
}

void along_the_width(int start_v, int n, int** matrix, int* DIST) {
    queue<int> q;
    q.push(start_v);
    DIST[start_v] = 0;

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        for (int i = 0; i < n; i++) {
            if (matrix[v][i] == 1 && DIST[i] == -1) {
                q.push(i);
                DIST[i] = DIST[v] + 1;
            }
        }
    }
}

void along_the_width_list(int start_v, Node** adjList, int* DIST) {
    queue<int> q;
    q.push(start_v);
    DIST[start_v] = 0;

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        Node* curr = adjList[v];

        while (curr != NULL) {
            int neighbor = curr->vertex;

            if (DIST[neighbor] == -1) {
                q.push(neighbor);
                DIST[neighbor] = DIST[v] + 1;
            }

            curr = curr->next;
        }
    }
}

void Go_deep_matrix(int v, int n, int** matrix, int* DIST) {
    for (int i = 0; i < n; i++) {
        if (matrix[v][i] == 1 &&
            (DIST[i] == -1 || DIST[i] > DIST[v] + 1)) {

            DIST[i] = DIST[v] + 1;
            Go_deep_matrix(i, n, matrix, DIST);
        }
    }
}

void Go_deep_list(int v, Node** adjList, int* DIST) {
    Node* curr = adjList[v];

    while (curr != NULL) {
        int neighbor = curr->vertex;

        if (DIST[neighbor] == -1 ||
            DIST[neighbor] > DIST[v] + 1) {

            DIST[neighbor] = DIST[v] + 1;
            Go_deep_list(neighbor, adjList, DIST);
        }

        curr = curr->next;
    }
}

// Вывод полного обхода BFS по матрице, включая все компоненты
void print_BFS_matrix(int n, int** matrix) {
    int* visited = (int*)calloc(n, sizeof(int));
    if (!visited) return;

    queue<int> q;

    printf("Порядок обхода: ");

    for (int start = 0; start < n; start++) {
        if (!visited[start]) {
            visited[start] = 1;
            q.push(start);

            while (!q.empty()) {
                int v = q.front();
                q.pop();

                printf("%d ", v + 1);

                for (int i = 0; i < n; i++) {
                    if (matrix[v][i] == 1 && !visited[i]) {
                        visited[i] = 1;
                        q.push(i);
                    }
                }
            }
        }
    }

    printf("\n");
    free(visited);
}

// Вывод полного обхода BFS по спискам смежности
void print_BFS_list(int n, Node** adjList) {
    int* visited = (int*)calloc(n, sizeof(int));
    if (!visited) return;

    queue<int> q;

    printf("Порядок обхода: ");

    for (int start = 0; start < n; start++) {
        if (!visited[start]) {
            visited[start] = 1;
            q.push(start);

            while (!q.empty()) {
                int v = q.front();
                q.pop();

                printf("%d ", v + 1);

                Node* curr = adjList[v];

                while (curr != NULL) {
                    int neighbor = curr->vertex;

                    if (!visited[neighbor]) {
                        visited[neighbor] = 1;
                        q.push(neighbor);
                    }

                    curr = curr->next;
                }
            }
        }
    }

    printf("\n");
    free(visited);
}

// Рекурсивный DFS по матрице для вывода порядка обхода
void print_DFS_matrix_recursive(int v, int n, int** matrix, int* visited) {
    visited[v] = 1;
    printf("%d ", v + 1);

    for (int i = 0; i < n; i++) {
        if (matrix[v][i] == 1 && !visited[i]) {
            print_DFS_matrix_recursive(i, n, matrix, visited);
        }
    }
}

void print_DFS_matrix(int n, int** matrix) {
    int* visited = (int*)calloc(n, sizeof(int));
    if (!visited) return;

    printf("Порядок обхода: ");

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            print_DFS_matrix_recursive(i, n, matrix, visited);
        }
    }

    printf("\n");
    free(visited);
}

// Рекурсивный DFS по спискам смежности для вывода порядка обхода
void print_DFS_list_recursive(int v, Node** adjList, int* visited) {
    visited[v] = 1;
    printf("%d ", v + 1);

    Node* curr = adjList[v];

    while (curr != NULL) {
        int neighbor = curr->vertex;

        if (!visited[neighbor]) {
            print_DFS_list_recursive(neighbor, adjList, visited);
        }

        curr = curr->next;
    }
}

void print_DFS_list(int n, Node** adjList) {
    int* visited = (int*)calloc(n, sizeof(int));
    if (!visited) return;

    printf("Порядок обхода: ");

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            print_DFS_list_recursive(i, adjList, visited);
        }
    }

    printf("\n");
    free(visited);
}

// Выполнение BFS по всем компонентам графа для замера времени
void BFS_matrix_all(int n, int** matrix, int* DIST) {
    for (int i = 0; i < n; i++) DIST[i] = -1;

    for (int i = 0; i < n; i++) {
        if (DIST[i] == -1) {
            along_the_width(i, n, matrix, DIST);
        }
    }
}

void BFS_list_all(int n, Node** adjList, int* DIST) {
    for (int i = 0; i < n; i++) DIST[i] = -1;

    for (int i = 0; i < n; i++) {
        if (DIST[i] == -1) {
            along_the_width_list(i, adjList, DIST);
        }
    }
}

void DFS_matrix_all(int n, int** matrix, int* DIST) {
    for (int i = 0; i < n; i++) DIST[i] = -1;

    for (int i = 0; i < n; i++) {
        if (DIST[i] == -1) {
            DIST[i] = 0;
            Go_deep_matrix(i, n, matrix, DIST);
        }
    }
}

void DFS_list_all(int n, Node** adjList, int* DIST) {
    for (int i = 0; i < n; i++) DIST[i] = -1;

    for (int i = 0; i < n; i++) {
        if (DIST[i] == -1) {
            DIST[i] = 0;
            Go_deep_list(i, adjList, DIST);
        }
    }
}

// Замер времени всех четырех алгоритмов для заданного размера графа
void measure_time(int n, int p) {
    int** matrix = create_matrix(n);

    if (!matrix) {
        printf("Ошибка выделения памяти!\n");
        return;
    }

    int* DIST = (int*)malloc(n * sizeof(int));

    if (!DIST) {
        free_matrix(matrix, n);
        printf("Ошибка выделения памяти!\n");
        return;
    }

    generate_graph(matrix, n, p);

    Node** adjList = matrixToAdjList(matrix, n);

    if (!adjList) {
        free_matrix(matrix, n);
        free(DIST);
        printf("Ошибка выделения памяти!\n");
        return;
    }

    chrono::steady_clock::time_point t1, t2;

    double time1, time2, time3, time4;

    t1 = chrono::steady_clock::now();
    BFS_matrix_all(n, matrix, DIST);
    t2 = chrono::steady_clock::now();
    time1 = chrono::duration<double, nano>(t2 - t1).count();

    t1 = chrono::steady_clock::now();
    BFS_list_all(n, adjList, DIST);
    t2 = chrono::steady_clock::now();
    time2 = chrono::duration<double, nano>(t2 - t1).count();

    t1 = chrono::steady_clock::now();
    DFS_matrix_all(n, matrix, DIST);
    t2 = chrono::steady_clock::now();
    time3 = chrono::duration<double, nano>(t2 - t1).count();

    t1 = chrono::steady_clock::now();
    DFS_list_all(n, adjList, DIST);
    t2 = chrono::steady_clock::now();
    time4 = chrono::duration<double, nano>(t2 - t1).count();

    printf("| %10d | %15.2f | %15.2f | %15.2f | %15.2f |\n",
        n, time1, time2, time3, time4);

    freeAdjList(adjList, n);
    free_matrix(matrix, n);
    free(DIST);
}

// Сравнительная таблица для графов на 100, 200 и 500 вершинах
void compare_algorithms(int p) {
    printf("\nСРАВНЕНИЕ ВРЕМЕНИ РАБОТЫ АЛГОРИТМОВ\n");
    printf("Вероятность появления ребра: %d%%\n", p);

    printf("+------------+-----------------+-----------------+-----------------+-----------------+\n");
    printf("| Вершины    | BFS (матрица)   | BFS (списки)    | DFS (матрица)   | DFS (списки)    |\n");
    printf("+------------+-----------------+-----------------+-----------------+-----------------+\n");

    measure_time(100, p);
    measure_time(200, p);
    measure_time(500, p);

    printf("+------------+-----------------+-----------------+-----------------+-----------------+\n");
}

int main() {
    srand((unsigned int)time(NULL));

    int n;
    int p;
    int start_v;

    printf("\nВведите количество вершин: ");

    if (scanf("%d", &n) != 1 || n < 1) {
        printf("Некорректное количество вершин!\n");
        return 1;
    }

    printf("Введите вероятность появления ребра (0-100%%): ");

    if (scanf("%d", &p) != 1 || p < 0 || p > 100) {
        printf("Некорректная вероятность\n");
        return 1;
    }

    int** matrix = create_matrix(n);

    if (!matrix) {
        printf("Ошибка выделения памяти\n");
        return 1;
    }

    int* DIST = (int*)malloc(n * sizeof(int));

    if (!DIST) {
        free_matrix(matrix, n);
        printf("Ошибка выделения памяти\n");
        return 1;
    }

    generate_graph(matrix, n, p);

    printf("\nСгенерированный граф:\n");
    print_matrix(matrix, n);

    Node** adjList = matrixToAdjList(matrix, n);

    if (!adjList) {
        free_matrix(matrix, n);
        free(DIST);
        printf("Ошибка выделения памяти!\n");
        return 1;
    }

    printAdjList(adjList, n);

    printf("\nВведите начальную вершину (от 1 до %d): ", n);

    if (scanf("%d", &start_v) != 1 ||
        start_v < 1 || start_v > n) {

        printf("Некорректный номер вершины\n");
        freeAdjList(adjList, n);
        free_matrix(matrix, n);
        free(DIST);
        return 1;
    }

    start_v--;

    printf("\n BFS по матрице \n");
    reset_dist(DIST, n, start_v);
    along_the_width(start_v, n, matrix, DIST);
    print_dist(DIST, n, start_v);

    printf("\n BFS по спискам \n");
    reset_dist(DIST, n, start_v);
    along_the_width_list(start_v, adjList, DIST);
    print_dist(DIST, n, start_v);

    printf("\n DFS по матрице \n");
    reset_dist(DIST, n, start_v);
    Go_deep_matrix(start_v, n, matrix, DIST);
    print_dist(DIST, n, start_v);

    printf("\n DFS по спискам \n");
    reset_dist(DIST, n, start_v);
    Go_deep_list(start_v, adjList, DIST);
    print_dist(DIST, n, start_v);

    // Вывод полного порядка обхода всех компонент графа
    printf("\nПОЛНЫЙ ПОРЯДОК ОБХОДА ГРАФА\n");

    printf("\nBFS по матрице:\n");
    print_BFS_matrix(n, matrix);

    printf("\nBFS по спискам:\n");
    print_BFS_list(n, adjList);

    printf("\nDFS по матрице:\n");
    print_DFS_matrix(n, matrix);

    printf("\nDFS по спискам:\n");
    print_DFS_list(n, adjList);

    freeAdjList(adjList, n);
    free_matrix(matrix, n);
    free(DIST);

    // Сравнение времени работы алгоритмов на графах разного размера
    compare_algorithms(p);

    return 0;
}
//добавит результат обхода (изолированные тоже) , в конце результат работы замерать по 100 200 500 и просчитать все 4 обхода для сравнения оформление в таблице