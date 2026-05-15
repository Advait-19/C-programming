class Edge:
    def __init__(self, u, v, w):
        self.u = u
        self.v = v
        self.w = w

def find(parent, x):
    if parent[x] != x:
        parent[x] = find(parent, parent[x])
    return parent[x]

def union(parent, x, y):
    parent[find(x)] = find(y)

def kruskal():
    n, m = map(int, input("Enter number of nodes and edges: ").split())
    edges = []
    print("Enter each edge as: node1 node2 weight")
    for _ in range(m):
        u, v, w = map(int, input().split())
        edges.append(Edge(u - 1, v - 1, w))  # Convert to 0-based indexing

    edges.sort(key=lambda e: e.w)
    parent = [i for i in range(n)]
    mst_cost = 0
    count = 0

    print("\nSelected Edges (u, v) and their costs in MST:")
    for edge in edges:
        if count == n - 1:
            break
        pu, pv = find(parent, edge.u), find(parent, edge.v)
        if pu != pv:
            print(f"{edge.u + 1} -- {edge.v + 1} cost: {edge.w}")
            mst_cost += edge.w
            union(parent, pu, pv)
            count += 1

    print("Total cost of MST:", mst_cost)

# --- Driver ---
if __name__ == "__main__":
    kruskal()
