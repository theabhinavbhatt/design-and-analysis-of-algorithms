/* Experiment 6: Dijkstra’s vs. Bellman-Ford Algorithm (Single-Source Shortest Path) */
#include <stdio.h>
#include <limits.h>
#include <stdbool.h>

#define MAX 50
#define INF 1000000000

typedef struct {
    int u, v, w;
} Edge;

int minDistance(int dist[], bool visited[], int V) {
    int min = INF, minIndex = -1;
    for (int v = 0; v < V; v++) {
        if (!visited[v] && dist[v] <= min) {
            min = dist[v];
            minIndex = v;
        }
    }
    return minIndex;
}

void dijkstra(int graph[MAX][MAX], int V, int src) {
    int dist[MAX];
    bool visited[MAX];

    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        visited[i] = false;
    }
    dist[src] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = minDistance(dist, visited, V);
        if (u == -1) break;
        visited[u] = true;

        for (int v = 0; v < V; v++) {
            if (!visited[v] && graph[u][v] != 0 && graph[u][v] < INF &&
                dist[u] != INF && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    printf("\n[Dijkstra's Algorithm] Shortest distances from vertex %d:\n", src);
    for (int i = 0; i < V; i++) {
        if (dist[i] >= INF / 2)
            printf("  To %d: INF\n", i);
        else
            printf("  To %d: %d\n", i, dist[i]);
    }
}

void bellmanFord(Edge edges[], int V, int E, int src) {
    int dist[MAX];
    for (int i = 0; i < V; i++) {
        dist[i] = INF;
    }
    dist[src] = 0;

    for (int i = 1; i <= V - 1; i++) {
        for (int j = 0; j < E; j++) {
            int u = edges[j].u;
            int v = edges[j].v;
            int w = edges[j].w;
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }

    for (int j = 0; j < E; j++) {
        int u = edges[j].u;
        int v = edges[j].v;
        int w = edges[j].w;
        if (dist[u] != INF && dist[u] + w < dist[v]) {
            printf("\n[Bellman-Ford Algorithm] Negative weight cycle detected!\n");
            return;
        }
    }

    printf("\n[Bellman-Ford Algorithm] Shortest distances from vertex %d:\n", src);
    for (int i = 0; i < V; i++) {
        if (dist[i] >= INF / 2)
            printf("  To %d: INF\n", i);
        else
            printf("  To %d: %d\n", i, dist[i]);
    }
}

int main() {
    int V, E, src;
    printf("Enter number of vertices and edges: ");
    scanf("%d %d", &V, &E);

    int graph[MAX][MAX];
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            graph[i][j] = (i == j) ? 0 : INF;
        }
    }

    Edge edges[MAX * MAX];
    printf("Enter edges (u v weight) [0-indexed]:\n");
    for (int i = 0; i < E; i++) {
        scanf("%d %d %d", &edges[i].u, &edges[i].v, &edges[i].w);
        if (edges[i].w < graph[edges[i].u][edges[i].v]) {
            graph[edges[i].u][edges[i].v] = edges[i].w;
        }
    }

    printf("Enter source vertex: ");
    scanf("%d", &src);

    dijkstra(graph, V, src);
    bellmanFord(edges, V, E, src);

    printf("\nComparison Summary:\n");
    printf("  Dijkstra: O(V^2) array / O((V+E) log V) min-heap; fails on negative edge weights.\n");
    printf("  Bellman-Ford: O(V*E); supports negative weights and detects negative cycles.\n");
    return 0;
}