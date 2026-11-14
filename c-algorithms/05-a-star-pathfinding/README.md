# 05 · A* Search on a Grid

**Category:** Artificial Intelligence · Informed Search

## Question

A robot moves on a 2D grid (up/down/left/right, each step costs 1). Some cells are walls `#`. Find the **shortest** path from `S` to `G` and draw it on the grid.

A* is used in games, robotics, and map navigation.

## Example

```
S***#.......
.##*#.####..
.#**#.***#..
.#*###*#*#.#
.#*****#*#..
.#####.#*##.
...#...#****
.#...#.###.G
Shortest path: 24 steps
```

## Approach

Always expand the open node with the lowest `f(n) = g(n) + h(n)`, where `g` is the cost so far and `h` is the **Manhattan distance** to the goal. Because Manhattan distance never overestimates the true cost on a 4-connected grid (it is *admissible*), A* is guaranteed to find an optimal path, while expanding far fewer nodes than BFS/Dijkstra.

## Complexity

- **Time:** O((R·C) log(R·C)) with a heap; the simple array scan here is O((R·C)²)
- **Space:** O(R·C)

## Run

```bash
gcc -Wall -O2 solution.c -o solution
./solution
```
