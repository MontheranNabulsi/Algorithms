# 03 · 0/1 Knapsack

**Category:** Computer Engineering · Dynamic Programming

## Question

You have `n` items, each with a weight and a value, and a bag with capacity `W`. Each item can be taken **at most once**. Choose items to maximize total value without exceeding `W`, and list which items were chosen.

## Example

```
Items (w, v): Laptop(5,10) Camera(4,40) Book(2,5) Jacket(3,30) Headphones(1,15)
Capacity: 10
Output: max value 90 -> Camera, Jacket, Book, Headphones
```

## Approach

`dp[i][c]` = best value using the first `i` items with capacity `c`.
For each item: either skip it (`dp[i-1][c]`) or take it (`dp[i-1][c - w] + v`), whichever is larger. Walk back through the table to recover the chosen items — whenever `dp[i][c] != dp[i-1][c]`, item `i` was taken.

## Complexity

- **Time:** O(n · W)
- **Space:** O(n · W)

## Run

```bash
gcc -Wall -O2 solution.c -o solution
./solution
```
