# 06 · Minimax with Alpha-Beta Pruning (Tic-Tac-Toe)

**Category:** Artificial Intelligence · Adversarial Search / Game Theory

## Question

Given a Tic-Tac-Toe position where it is **X's turn**, find the best move for X assuming O also plays perfectly. Then let the AI play a full game against itself from an empty board.

## Example

```
X | O | X
  | O |
  |   |
Best move for X: cell 7 (row 2, col 1) — blocks O's column.
AI vs AI from empty board -> draw
```

## Approach

**Minimax** explores the game tree: X (maximizer) picks the move with the highest score, O (minimizer) picks the lowest. Terminal scores are `+10 - depth` for an X win, `depth - 10` for an O win, `0` for a draw (depth makes the AI prefer faster wins).
**Alpha-beta pruning** keeps the best guaranteed scores `alpha` (for X) and `beta` (for O) and stops exploring a branch once `alpha >= beta` — same result, fewer nodes.

## Complexity

- **Time:** O(b^d) worst case, ≈ O(b^(d/2)) with good ordering
- **Space:** O(d) recursion depth

## Run

```bash
gcc -Wall -O2 solution.c -o solution
./solution
```
