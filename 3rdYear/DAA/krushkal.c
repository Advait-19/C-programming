#include <stdio.h>
#include <stdlib.h>

#define MAX 100

// Edge structure
struct Edge {
    int u, v;
    int w;
};

// Function for comparison in qsort
int cmp(const void *a, const void *b) {
    struct Edge *e1 = (struct Edge *)a;
    struct Edge *e2 = (struct Edge *)b;
    return e1->w - e2->w;
}

// Disjoint set (Union-Find) functions
int parent[MAX];

int find(int x) {
    if (parent[x] != x)
        parent[x] = find(parent[x]);
    return parent[x];
}

void unionSets(int x, int y) {
    parent[find(x)] = find(y);
}

int main() {
    int n, m;
    struct Edge edges[MAX];
    int mstCost = 0;

    printf("Enter number of nodes and edges:");
    scanf("%d %d", &n, &m);
    printf("Enter each edge as: node1 node2 weight\n");

    for (int i = 0; i < m; i++) {
        scanf("%d %d %d", &edges[i].u, &edges[i].v, &edges[i].w);
        // Convert to 0-based index internally for simplification
        edges[i].u--;
        edges[i].v--;
    }

    // Sort edges by weight
    qsort(edges, m, sizeof(struct Edge), cmp);

    // Initialize disjoint set
    for (int i = 0; i < n; i++)
        parent[i] = i;

    printf("Selected Edges (u, v) and their costs in MST:\n");
    int cnt = 0;
    for (int i = 0; i < m && cnt < n-1; i++) {
        int u = edges[i].u;
        int v = edges[i].v;
        int pu = find(u);
        int pv = find(v);

        if (pu != pv) {
            printf("\n%d -- %d cost: %d\n", u+1, v+1, edges[i].w); // Output as 1-indexed
            mstCost += edges[i].w;
            unionSets(pu, pv);
            cnt++;
        }
    }
    printf("Total cost of MST: %d", mstCost);

    return 0;
}
