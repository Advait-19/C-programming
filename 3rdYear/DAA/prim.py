import sys

MAX = 100

def read_adj_matrix(filename):
    with open(filename, 'r') as f:
        n = int(f.readline().strip())
        adj = [list(map(int, f.readline().split())) for _ in range(n)]
    return n, adj

def prim_mst(adj, start):
    n = len(adj)
    key = [sys.maxsize] * n
    parent = [-1] * n
    mst_set = [False] * n    
    mst = [[0]*n for _ in range(n)]  # MST adjacency matrix

    key[start] = 0

    for _ in range(n):
        # Find vertex with minimum key value not yet in MST
        u = min((key[v], v) for v in range(n) if not mst_set[v])[1]
        mst_set[u] = True

        for v in range(n):
            if adj[u][v] != 0 and not mst_set[v] and adj[u][v] < key[v]:
                key[v] = adj[u][v]
                parent[v] = u

    total_cost = 0
    for i in range(1, n):
        if parent[i] != -1:
            u, v = parent[i], i
            mst[u][v] = adj[u][v]
            mst[v][u] = adj[u][v]
            total_cost += adj[u][v]

    print("\nCost Adjacency Matrix for MST:")
    for row in mst:
        print(*row)
    print("Total cost of MST:", total_cost)

# --- Driver Code ---
if __name__ == "__main__":
    n, adj = read_adj_matrix("input.dat")
    start = int(input(f"Enter starting vertex (1 to {n}): ")) - 1
    prim_mst(adj, start)
