/*
 * Problem 03 - 0/1 Knapsack (Dynamic Programming)
 *
 * You have n items, each with a weight w[i] and a value v[i], and a bag
 * with capacity W. Each item can be taken at most once. Maximize the
 * total value without exceeding the capacity, and report which items
 * were chosen.
 *
 * dp[i][c] = best value using the first i items with capacity c
 * dp[i][c] = max(dp[i-1][c], dp[i-1][c - w[i]] + v[i])   if w[i] <= c
 *
 * Time:  O(n * W)
 * Space: O(n * W)  (kept 2D so we can reconstruct the chosen items)
 *
 * Build: gcc -Wall -O2 solution.c -o solution
 */
#include <stdio.h>

#define N 5
#define W 10

static int max(int a, int b) { return a > b ? a : b; }

int main(void)
{
    const char *name[N] = {"Laptop", "Camera", "Book", "Jacket", "Headphones"};
    int weight[N]       = {5,        4,        2,      3,        1};
    int value[N]        = {10,       40,       5,      30,       15};

    static int dp[N + 1][W + 1];

    for (int i = 1; i <= N; i++) {
        for (int c = 0; c <= W; c++) {
            dp[i][c] = dp[i - 1][c];                       /* skip item */
            if (weight[i - 1] <= c)                        /* take item */
                dp[i][c] = max(dp[i][c],
                               dp[i - 1][c - weight[i - 1]] + value[i - 1]);
        }
    }

    printf("Capacity: %d\n", W);
    printf("Maximum value: %d\n", dp[N][W]);
    printf("Chosen items:\n");

    /* walk back through the table to find which items were taken */
    int c = W, total_w = 0;
    for (int i = N; i >= 1; i--) {
        if (dp[i][c] != dp[i - 1][c]) {
            printf("  - %-10s (weight %d, value %d)\n",
                   name[i - 1], weight[i - 1], value[i - 1]);
            c -= weight[i - 1];
            total_w += weight[i - 1];
        }
    }
    printf("Total weight used: %d\n", total_w);
    return 0;
}
