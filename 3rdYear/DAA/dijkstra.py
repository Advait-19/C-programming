import sys

MAX = 100

def read_adj_matrix(filename):
    with open(filename, 'r') as f:
        n = int(f.readline().strip())
        graph = [list(map(int, f.readline().split())) for _ in range(n)]
    return n, graph

def dijkstra(graph, src):
    n = len(graph)
    dist = [sys.maxsize] * n
    prev = [-1] * n
    visited = [False] * n

    dist[src] = 0

    for _ in range(n - 1):
        u = min((dist[i], i) for i in range(n) if not visited[i])[1]
        visited[u] = True

        for v in range(n):
            if graph[u][v] > 0 and not visited[v]:
                if dist[u] + graph[u][v] < dist[v]:
                    dist[v] = dist[u] + graph[u][v]
                    prev[v] = u

    print(f"\nShortest distances from Source {src + 1}:")
    for i in range(n):
        print(f"To {i + 1}: {'Unreachable' if dist[i] == sys.maxsize else dist[i]}")

    print(f"\nShortest Paths from Source {src + 1}:")
    for i in range(n):
        if i == src:
            continue
        if dist[i] == sys.maxsize:
            print(f"To {i + 1}: No Path")
            continue
        path = []
        v = i
        while v != -1:
            path.append(v + 1)
            v = prev[v]
        path.reverse()
        print(f"To {i + 1}: {' -> '.join(map(str, path))} (Distance: {dist[i]})")

# --- Driver ---
if __name__ == "__main__":
    n, graph = read_adj_matrix("input2.dat")
    s = int(input(f"Enter starting vertex (1 to {n}): ")) - 1
    dijkstra(graph, s)
