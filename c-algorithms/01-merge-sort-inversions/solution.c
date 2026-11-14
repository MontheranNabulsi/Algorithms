/*
 * Problem 01 - Merge Sort & Counting Inversions
 *
 * Sort an array of integers in ascending order using merge sort and,
 * at the same time, count the number of inversions: pairs (i, j) with
 * i < j and a[i] > a[j].
 *
 * Time:  O(n log n)
 * Space: O(n)
 *
 * Build: gcc -Wall -O2 solution.c -o solution
 */
#include <stdio.h>
#include <stdlib.h>

/* Merge a[lo..mid] and a[mid+1..hi]; return inversions found across halves. */
static long long merge(int *a, int *tmp, int lo, int mid, int hi)
{
    int i = lo, j = mid + 1, k = lo;
    long long inv = 0;

    while (i <= mid && j <= hi) {
        if (a[i] <= a[j]) {
            tmp[k++] = a[i++];
        } else {
            /* a[i..mid] are all greater than a[j] -> each forms an inversion */
            inv += (mid - i + 1);
            tmp[k++] = a[j++];
        }
    }
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= hi)  tmp[k++] = a[j++];

    for (k = lo; k <= hi; k++) a[k] = tmp[k];
    return inv;
}

static long long merge_sort(int *a, int *tmp, int lo, int hi)
{
    if (lo >= hi) return 0;
    int mid = lo + (hi - lo) / 2;
    long long inv = 0;
    inv += merge_sort(a, tmp, lo, mid);
    inv += merge_sort(a, tmp, mid + 1, hi);
    inv += merge(a, tmp, lo, mid, hi);
    return inv;
}

static void print_array(const char *label, const int *a, int n)
{
    printf("%s", label);
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
}

int main(void)
{
    int a[] = {8, 4, 2, 1, 7, 3, 6, 5};
    int n = (int)(sizeof a / sizeof a[0]);
    int *tmp = malloc(n * sizeof *tmp);
    if (!tmp) return 1;

    print_array("Input:      ", a, n);
    long long inv = merge_sort(a, tmp, 0, n - 1);
    print_array("Sorted:     ", a, n);
    printf("Inversions: %lld\n", inv);

    free(tmp);
    return 0;
}
