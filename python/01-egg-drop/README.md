# 01 · Egg Drop (Ball Drop) Problem

**Category:** Dynamic Programming · Python

## Question

<img width="889" height="234" alt="question" src="https://github.com/user-attachments/assets/136f820a-3750-4b66-97d3-1a4fb9b8dc8a" />

You have a building with `N` floors and `M` identical balls. There is a critical floor: a ball dropped from that floor or higher breaks, and a ball dropped below it survives. A ball that survives can be reused. Find the **minimum number of drops** that guarantees you find the critical floor in the worst case.

## Example

```
N=10  floors, M=1 ball  -> 10 drops
N=10  floors, M=2 balls ->  4 drops
N=100 floors, M=2 balls -> 14 drops
N=100 floors, M=3 balls ->  9 drops
```

## Approach

Turn the question around: with `i` balls and `d` drops, how many floors can be fully tested?

```
f(i, d) = f(i - 1, d - 1)   # ball breaks: test the floors below
        + f(i,     d - 1)   # ball survives: test the floors above
        + 1                 # the floor we just dropped from
```

Increase `d` until `f(M, d) >= N`. Only one row is kept, updated from high to low so each update reads the previous row's values.

## Complexity

- **Time:** O(M · answer), where the answer is at most N
- **Space:** O(M)

## Run

```bash
python3 solution.py
```
