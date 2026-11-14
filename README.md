# Algorithms

Algorithm problems with worked solutions.

## Egg Drop Problem (Python)

<img width="889" height="234" alt="question" src="https://github.com/user-attachments/assets/136f820a-3750-4b66-97d3-1a4fb9b8dc8a" />

Solution: [`Solution`](Solution)

## Computer Engineering & AI Algorithms in C

Each folder in [`c-algorithms/`](c-algorithms) has a `README.md` with the question, an example, the approach and its complexity, plus a self-contained `solution.c`.

| #  | Problem | Area | Technique |
|----|---------|------|-----------|
| 01 | [Merge Sort & Counting Inversions](c-algorithms/01-merge-sort-inversions) | Computer Engineering | Divide & conquer |
| 02 | [Dijkstra's Shortest Path](c-algorithms/02-dijkstra-shortest-path) | Computer Engineering | Graphs, greedy |
| 03 | [0/1 Knapsack](c-algorithms/03-knapsack-01) | Computer Engineering | Dynamic programming |
| 04 | [Longest Common Subsequence](c-algorithms/04-longest-common-subsequence) | Computer Engineering | Dynamic programming, strings |
| 05 | [A* Search on a Grid](c-algorithms/05-a-star-pathfinding) | AI | Informed (heuristic) search |
| 06 | [Minimax with Alpha-Beta (Tic-Tac-Toe)](c-algorithms/06-minimax-tic-tac-toe) | AI | Adversarial search |
| 07 | [K-Means Clustering](c-algorithms/07-k-means-clustering) | AI / ML | Unsupervised learning |
| 08 | [Neural Network learning XOR](c-algorithms/08-neural-network-xor) | AI / Deep Learning | Backpropagation |

### Build & run

```bash
cd c-algorithms
make          # compile all solutions
make run      # compile and run all of them
make clean    # remove binaries
```

Or compile one solution on its own:

```bash
gcc -Wall -O2 c-algorithms/05-a-star-pathfinding/solution.c -o astar
./astar
```

Requires only a C99 compiler (`gcc` or `clang`). Problems 07 and 08 need `-lm` for the math library.
