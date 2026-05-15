#include <stdio.h>
#include <stdlib.h>

#define MAX 100
#define INF 99999

void printPath(int path[MAX][MAX], int u, int v) {
    if (path[u][v] == -1) {
        printf("%d", u + 1);
        return;
    }
    printPath(path, u, path[u][v]);
    printf("-->");
    printPath(path, path[u][v], v);
}

int main() {
    int n, i, j, k, u, v;
    int dist[MAX][MAX], path[MAX][MAX];
    FILE *fp;

    printf("Number of Vertices: ");
    scanf("%d", &n);

    fp = fopen("inDiAdjMat2.dat", "r");
    if (!fp) {
        printf("File not found!\n");
        return 1;
    }

    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++) {
            int val;
            fscanf(fp, "%d", &val);
            if (val == 0 && i != j)
                dist[i][j] = INF;
            else
                dist[i][j] = val;
            path[i][j] = -1;
        }
    fclose(fp);

    for (k = 0; k < n; k++)
        for (i = 0; i < n; i++)
            for (j = 0; j < n; j++)
                if (dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    path[i][j] = k;
                }

    printf("\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (dist[i][j] == INF)
                printf("INF ");
            else
                printf("%d ", dist[i][j]);
        }
        printf("\n");
    }

    printf("Enter the source and destination vertex: ");
    scanf("%d %d", &u, &v);
    u--; v--;

    if (dist[u][v] == INF) {
        printf("No path exists from vertex %d to vertex %d\n", u+1, v+1);
    } else {
        printf("Shortest Path from vertex %d to vertex %d: ", u+1, v+1);
        printPath(path, u, v);
        printf("\nPath weight: %d\n", dist[u][v]);
    }

    return 0;
}
