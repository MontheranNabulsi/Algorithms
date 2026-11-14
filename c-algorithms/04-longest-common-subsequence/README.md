# 04 · Longest Common Subsequence (LCS)

**Category:** Computer Engineering · Dynamic Programming / Strings

## Question

Given two strings `A` and `B`, find the length of their longest common subsequence and print one such subsequence. A subsequence keeps the order of characters but does not need to be contiguous.

Used in `diff`, `git`, DNA sequence alignment, and plagiarism detection.

## Example

```
A = "ABCBDAB", B = "BDCABA"  ->  4, "BCBA"
A = "AGGTAB",  B = "GXTXAYB" ->  4, "GTAB"
```

## Approach

`dp[i][j]` = LCS length of the first `i` chars of A and first `j` chars of B.
- If `A[i-1] == B[j-1]`: `dp[i][j] = dp[i-1][j-1] + 1`
- Otherwise: `dp[i][j] = max(dp[i-1][j], dp[i][j-1])`

Reconstruct the string by walking back from `dp[n][m]`.

## Complexity

- **Time:** O(n · m)
- **Space:** O(n · m)

## Run

```bash
gcc -Wall -O2 solution.c -o solution
./solution
```
