#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX 100

int n;
void readAdjMatrix(char *filename, int adj[MAX][MAX]) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Cannot open file");
        exit(1);
    }
    fscanf(fp, "%d", &n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            fscanf(fp, "%d", &adj[i][j]);
    fclose(fp);
}

// Prim’s algorithm to compute MST
void primMST(int adj[MAX][MAX], int start) {
    int key[MAX];
    int parent[MAX];
    int mstSet[MAX];
    int mst[MAX][MAX];

    for (int i = 0; i < n; i++) {
        key[i] = INT_MAX;
        mstSet[i] = 0;
        parent[i] = -1;
        for (int j = 0; j < n; j++)
            mst[i][j] = 0;
    }

    key[start] = 0;
    parent[start] = -1;

    for (int count = 0; count < n; count++) {
        int min = INT_MAX, u = -1;
        for (int v = 0; v < n; v++)
            if (!mstSet[v] && key[v] < min) {
                min = key[v];
                u = v;
            }
        mstSet[u] = 1;

        for (int v = 0; v < n; v++) {
            if (adj[u][v] && !mstSet[v] && adj[u][v] < key[v]) {
                key[v] = adj[u][v];
                parent[v] = u;
            }
        }
    }

    int totalCost = 0;
    for (int i = 1; i < n; i++) {
        if (parent[i] != -1) {
            mst[i][parent[i]] = adj[i][parent[i]];
            mst[parent[i]][i] = adj[i][parent[i]];
            totalCost += adj[i][parent[i]];
        }
    }

    printf("Cost Adjacency Matrix for MST:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%d ", mst[i][j]);
        printf("\n");
    }
    printf("Total cost of MST: %d", totalCost);
}

int main() {
    int adj[MAX][MAX];
    int s;
    readAdjMatrix("input.dat", adj);
    printf("Enter the starting vertex (1 to %d): ", n);
    scanf("%d", &s);
    primMST(adj, s-1); // Adjust for 0-indexing
    return 0;
}
