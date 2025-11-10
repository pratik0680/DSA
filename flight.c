#include <stdio.h>

#define MAX 10

int graph[MAX][MAX];
int visited[MAX];
int n;

void createGraph() {
    int i, j;
    printf("Enter number of cities: ");
    scanf("%d", &n);
    printf("Enter adjacency matrix (cost/time between cities):\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            scanf("%d", &graph[i][j]);
        }
    }
}

void DFS(int v) {
    visited[v] = 1;
    for (int i = 0; i < n; i++) {
        if (graph[v][i] != 0 && visited[i] == 0)
            DFS(i);
    }
}

int isConnected() {
    for (int i = 0; i < n; i++) visited[i] = 0;
    DFS(0);
    for (int i = 0; i < n; i++) {
        if (visited[i] == 0)
            return 0;
    }
    return 1;
}

int main() {
    createGraph();
    printf("\nAdjacency Matrix\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%d ", graph[i][j]);
        printf("\n");
    }
    if (isConnected())
        printf("\n The flight network is connected.\n");
    else
        printf("\n The flight network is NOT connected.\n");
    return 0;
}