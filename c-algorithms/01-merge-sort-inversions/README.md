# 01 · Merge Sort & Counting Inversions

**Category:** Computer Engineering · Sorting / Divide & Conquer

## Question

Given an array of `n` integers, sort it in ascending order **and** count the number of *inversions*: pairs `(i, j)` where `i < j` and `a[i] > a[j]`.

The inversion count measures how far an array is from being sorted (0 = already sorted, `n(n-1)/2` = reverse sorted). It is used to compare rankings (e.g. recommendation systems).

## Example

```
Input:  8 4 2 1 7 3 6 5
Output: 1 2 3 4 5 6 7 8
        Inversions: 15
```

## Approach

Split the array in half, sort each half recursively, then merge. While merging, whenever an element from the right half is placed before remaining elements of the left half, each of those `mid - i + 1` left elements forms an inversion with it.

## Complexity

- **Time:** O(n log n)
- **Space:** O(n)

## Run

```bash
gcc -Wall -O2 solution.c -o solution
./solution
```
