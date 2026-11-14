/*
 * Problem 02 - Dijkstra's Shortest Path
 *
 * Given a weighted directed graph with non-negative edge weights and a
 * source vertex, find the shortest distance from the source to every
 * vertex and print the actual path.
 *
 * This version uses an adjacency matrix and a linear scan for the
 * minimum, which is simple and optimal for dense graphs.
 *
 * Time:  O(V^2)
 * Space: O(V^2) for the matrix, O(V) extra
 *
 * Build: gcc -Wall -O2 solution.c -o solution
 */
#include <stdio.h>
#include <limits.h>
#include <stdbool.h>

#define V   6
#define INF INT_MAX

static void print_path(const int *parent, int v)
{
    if (parent[v] == -1) {
        printf("%d", v);
        return;
    }
    print_path(parent, parent[v]);
    printf(" -> %d", v);
}

static void dijkstra(int graph[V][V], int src)
{
    int dist[V], parent[V];
    bool done[V];

    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        parent[i] = -1;
        done[i] = false;
    }
    dist[src] = 0;

    for (int iter = 0; iter < V; iter++) {
        /* pick the unfinished vertex with the smallest distance */
        int u = -1;
        for (int i = 0; i < V; i++)
            if (!done[i] && (u == -1 || dist[i] < dist[u]))
                u = i;

        if (u == -1 || dist[u] == INF) break;   /* rest unreachable */
        done[u] = true;

        /* relax all edges out of u */
        for (int v = 0; v < V; v++) {
            if (graph[u][v] > 0 && !done[v] && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }

    printf("Vertex  Distance  Path\n");
    for (int i = 0; i < V; i++) {
        if (dist[i] == INF) {
            printf("%-7d unreachable\n", i);
        } else {
            printf("%-7d %-9d ", i, dist[i]);
            print_path(parent, i);
            printf("\n");
        }
    }
}

int main(void)
{
    /* graph[u][v] = weight of edge u -> v, 0 = no edge */
    int graph[V][V] = {
        /* 0  1  2  3  4  5 */
        {  0, 7, 9, 0, 0,14 },  /* 0 */
        {  7, 0,10,15, 0, 0 },  /* 1 */
        {  9,10, 0,11, 0, 2 },  /* 2 */
        {  0,15,11, 0, 6, 0 },  /* 3 */
        {  0, 0, 0, 6, 0, 9 },  /* 4 */
        { 14, 0, 2, 0, 9, 0 },  /* 5 */
    };

    printf("Shortest paths from vertex 0:\n");
    dijkstra(graph, 0);
    return 0;
}
