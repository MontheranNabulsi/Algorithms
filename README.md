<div align="center">

# Algorithms

**Classic computer engineering and AI problems, each with a question, an explanation and a tested solution.**

[![build](https://github.com/MontheranNabulsi/Algorithms/actions/workflows/build.yml/badge.svg)](https://github.com/MontheranNabulsi/Algorithms/actions/workflows/build.yml)
![C](https://img.shields.io/badge/C-C99-00599C?logo=c&logoColor=white)
![Python](https://img.shields.io/badge/Python-3-3776AB?logo=python&logoColor=white)
![Problems](https://img.shields.io/badge/problems-9-brightgreen)

</div>

---

## Contents

- [Problems](#problems)
- [Repository layout](#repository-layout)
- [Getting started](#getting-started)
- [How each problem is organized](#how-each-problem-is-organized)

## Problems

### Computer Engineering

| #  | Problem | Technique | Time | Language |
|----|---------|-----------|------|----------|
| 01 | [Merge Sort & Counting Inversions](c-algorithms/01-merge-sort-inversions) | Divide & conquer | O(n log n) | C |
| 02 | [Dijkstra's Shortest Path](c-algorithms/02-dijkstra-shortest-path) | Graphs, greedy | O(V²) | C |
| 03 | [0/1 Knapsack](c-algorithms/03-knapsack-01) | Dynamic programming | O(n·W) | C |
| 04 | [Longest Common Subsequence](c-algorithms/04-longest-common-subsequence) | Dynamic programming | O(n·m) | C |
| —  | [Egg Drop Problem](python/01-egg-drop) | Dynamic programming | O(M·d) | Python |

### Artificial Intelligence

| #  | Problem | Technique | Time | Language |
|----|---------|-----------|------|----------|
| 05 | [A* Search on a Grid](c-algorithms/05-a-star-pathfinding) | Informed (heuristic) search | O(E log V) | C |
| 06 | [Minimax with Alpha-Beta (Tic-Tac-Toe)](c-algorithms/06-minimax-tic-tac-toe) | Adversarial search | O(b^(d/2)) | C |
| 07 | [K-Means Clustering](c-algorithms/07-k-means-clustering) | Unsupervised learning | O(i·N·K) | C |
| 08 | [Neural Network learning XOR](c-algorithms/08-neural-network-xor) | Backpropagation | O(epochs·weights) | C |

## Repository layout

```
.
├── c-algorithms/
│   ├── 01-merge-sort-inversions/
│   │   ├── README.md        # question, example, approach, complexity
│   │   └── solution.c
│   ├── ...
│   ├── 08-neural-network-xor/
│   └── Makefile             # build / run everything
├── python/
│   └── 01-egg-drop/
│       ├── README.md
│       └── solution.py
└── .github/workflows/
    └── build.yml            # CI: gcc + clang + python on every PR
```

## Getting started

```bash
git clone https://github.com/MontheranNabulsi/Algorithms.git
cd Algorithms/c-algorithms

make          # compile all C solutions
make run      # compile and run all of them
make clean    # remove binaries
```

Run a single problem:

```bash
gcc -Wall -O2 c-algorithms/05-a-star-pathfinding/solution.c -o astar && ./astar
python3 python/01-egg-drop/solution.py
```

Requirements: a C99 compiler (`gcc` or `clang`) and Python 3. Problems 07 and 08 link the math library (`-lm`), which the Makefile handles.

## How each problem is organized

Every problem folder contains:

1. **Question**: what needs to be solved
2. **Example**: input and the expected output
3. **Approach**: the idea behind the solution
4. **Complexity**: time and space
5. **Solution**: self-contained, commented code that runs with a built-in example

Every pull request is compiled with `gcc` and `clang` (warnings treated as errors), and every solution is run before it can be merged.

---

<div align="center">

Made by [Montheran Nabulsi](https://www.linkedin.com/in/montherannabulsi/)

</div>
