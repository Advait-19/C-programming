#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX 100

int n; // Number of vertices

void readAdjMat(const char* filename, int graph[MAX][MAX]) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Cannot open file!");
        exit(1);
    }
    fscanf(fp, "%d", &n);
    for (int i=0; i < n; i++) {
        for (int j=0; j < n; j++) {
            fscanf(fp, "%d", &graph[i][j]);
        }
    }
    fclose(fp);
}

void dijkstra(int graph[MAX][MAX], int src) {
    int dist[MAX], prev[MAX], visited[MAX] = {0};
    for (int i=0; i<n; i++) {
        dist[i] = INT_MAX;
        prev[i] = -1;
    }
    dist[src] = 0;

    for (int count=0; count<n-1; count++) {
        int min = INT_MAX, u = -1;
        for (int i=0; i<n; i++)
            if (!visited[i] && dist[i] < min) {
                min = dist[i];
                u = i;
            }
        if (u == -1)
            break; // All remaining vertices are unreachable

        visited[u] = 1;
        for (int v=0; v<n; v++) {
            if (graph[u][v]>0 && !visited[v] && dist[u]!=INT_MAX && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                prev[v] = u;
            }
        }
    }

    printf("Shortest distances from Source %d:", src+1);
    for (int i=0; i<n; i++) {
        printf("To %d: ", i+1);
        if (dist[i]==INT_MAX) printf("Unreachable");
        else printf("%d", dist[i]);
    }

    printf("Shortest Paths from Source %d:", src+1);
    for (int i=0; i<n; i++) {
        if (i == src) continue;
        printf("To %d: ", i+1);
        if (dist[i]==INT_MAX) {
            printf("No Path");
            continue;
        }
        int path[MAX], cnt=0, v=i;
        while (v != -1) {
            path[cnt++] = v;
            v = prev[v];
        }
        for (int j=cnt-1; j>=0; j--) {
            printf("%d", path[j]+1);
            if (j) printf(" -> ");
        }
        printf(" (Distance: %d)", dist[i]);
    }
}

int main() {
    int graph[MAX][MAX];
    int s;
    readAdjMat("input2.dat", graph);
    printf("Enter starting vertex (1 to %d): ", n);
    scanf("%d", &s);
    dijkstra(graph, s-1); // convert to 0-indexed
    return 0;
}
