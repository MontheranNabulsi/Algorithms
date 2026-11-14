# 02 · Dijkstra's Shortest Path

**Category:** Computer Engineering · Graphs / Networking

## Question

Given a weighted graph with **non-negative** edge weights and a source vertex, find the shortest distance from the source to every vertex, and print the path taken.

This is the core idea behind link-state routing protocols such as **OSPF**.

## Example

```
Source: 0
Vertex 4 -> distance 20, path 0 -> 2 -> 5 -> 4
```

## Approach

Keep a tentative distance for every vertex (∞ at first, 0 for the source). Repeatedly pick the unvisited vertex with the smallest distance, mark it final, and *relax* its edges: if `dist[u] + w(u,v) < dist[v]`, update `dist[v]` and remember `u` as the parent of `v`. Paths are rebuilt by following parents back to the source.

## Complexity

- **Time:** O(V²) with an array (O((V+E) log V) with a heap)
- **Space:** O(V)

## Run

```bash
gcc -Wall -O2 solution.c -o solution
./solution
```
