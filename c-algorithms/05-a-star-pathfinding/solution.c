/*
 * Problem 05 - A* Search on a Grid (AI: informed search)
 *
 * A robot moves on a 2D grid (up/down/left/right, cost 1 per step).
 * Some cells are walls ('#'). Find the shortest path from S to G using
 * A* search with the Manhattan-distance heuristic, then draw the path.
 *
 * f(n) = g(n) + h(n)
 *   g(n) = cost from start to n
 *   h(n) = |dx| + |dy| to the goal (admissible -> A* is optimal)
 *
 * The open list here is a simple array scan for clarity; a binary heap
 * would make each extraction O(log n).
 *
 * Time:  O(R*C * R*C) with the array scan, O(R*C log(R*C)) with a heap
 * Space: O(R*C)
 *
 * Build: gcc -Wall -O2 solution.c -o solution
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROWS 8
#define COLS 12

static char grid[ROWS][COLS + 1] = {
    "S...#.......",
    ".##.#.####..",
    ".#..#....#..",
    ".#.###.#.#.#",
    ".#.....#.#..",
    ".#####.#.##.",
    "...#...#....",
    ".#...#.###.G",
};

static int manhattan(int r1, int c1, int r2, int c2)
{
    return abs(r1 - r2) + abs(c1 - c2);
}

int main(void)
{
    int sr = -1, sc = -1, gr = -1, gc = -1;
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++) {
            if (grid[r][c] == 'S') { sr = r; sc = c; }
            if (grid[r][c] == 'G') { gr = r; gc = c; }
        }

    int g[ROWS][COLS], parent[ROWS][COLS];
    bool open[ROWS][COLS] = {{false}}, closed[ROWS][COLS] = {{false}};

    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++) { g[r][c] = INT_MAX; parent[r][c] = -1; }

    g[sr][sc] = 0;
    open[sr][sc] = true;

    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};
    int expanded = 0;
    bool found = false;

    while (1) {
        /* pick the open node with the lowest f = g + h (tie-break on h) */
        int br = -1, bc = -1, bf = INT_MAX, bh = INT_MAX;
        for (int r = 0; r < ROWS; r++)
            for (int c = 0; c < COLS; c++)
                if (open[r][c]) {
                    int h = manhattan(r, c, gr, gc);
                    int f = g[r][c] + h;
                    if (f < bf || (f == bf && h < bh)) { bf = f; bh = h; br = r; bc = c; }
                }

        if (br == -1) break;                 /* open list empty -> no path */
        open[br][bc] = false;
        closed[br][bc] = true;
        expanded++;

        if (br == gr && bc == gc) { found = true; break; }

        for (int d = 0; d < 4; d++) {
            int nr = br + dr[d], nc = bc + dc[d];
            if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS) continue;
            if (grid[nr][nc] == '#' || closed[nr][nc]) continue;

            int tentative = g[br][bc] + 1;
            if (tentative < g[nr][nc]) {
                g[nr][nc] = tentative;
                parent[nr][nc] = br * COLS + bc;
                open[nr][nc] = true;
            }
        }
    }

    if (!found) {
        printf("No path from S to G.\n");
        return 0;
    }

    /* mark the path on the grid */
    int cur = parent[gr][gc];
    while (cur != -1 && cur != sr * COLS + sc) {
        grid[cur / COLS][cur % COLS] = '*';
        cur = parent[cur / COLS][cur % COLS];
    }

    printf("Shortest path length: %d steps\n", g[gr][gc]);
    printf("Nodes expanded:       %d\n\n", expanded);
    for (int r = 0; r < ROWS; r++) printf("  %s\n", grid[r]);
    return 0;
}
