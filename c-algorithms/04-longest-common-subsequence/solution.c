/*
 * Problem 04 - Longest Common Subsequence (LCS)
 *
 * Given two strings A and B, find the length of their longest common
 * subsequence and print one such subsequence. A subsequence keeps the
 * order of characters but does not need them to be contiguous.
 *
 * dp[i][j] = LCS length of A[0..i-1] and B[0..j-1]
 *   if A[i-1] == B[j-1]: dp[i][j] = dp[i-1][j-1] + 1
 *   else:                dp[i][j] = max(dp[i-1][j], dp[i][j-1])
 *
 * Used in: diff tools, git, DNA sequence alignment, plagiarism checks.
 *
 * Time:  O(n * m)
 * Space: O(n * m)
 *
 * Build: gcc -Wall -O2 solution.c -o solution
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int lcs(const char *a, const char *b, char *out)
{
    int n = (int)strlen(a), m = (int)strlen(b);

    int **dp = malloc((n + 1) * sizeof *dp);
    for (int i = 0; i <= n; i++)
        dp[i] = calloc(m + 1, sizeof **dp);

    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            if (a[i - 1] == b[j - 1])
                dp[i][j] = dp[i - 1][j - 1] + 1;
            else
                dp[i][j] = dp[i - 1][j] > dp[i][j - 1] ? dp[i - 1][j] : dp[i][j - 1];

    /* reconstruct the subsequence by walking back from dp[n][m] */
    int len = dp[n][m];
    out[len] = '\0';
    int i = n, j = m, k = len - 1;
    while (i > 0 && j > 0) {
        if (a[i - 1] == b[j - 1]) {
            out[k--] = a[i - 1];
            i--; j--;
        } else if (dp[i - 1][j] >= dp[i][j - 1]) {
            i--;
        } else {
            j--;
        }
    }

    for (int r = 0; r <= n; r++) free(dp[r]);
    free(dp);
    return len;
}

int main(void)
{
    const char *pairs[][2] = {
        {"ABCBDAB", "BDCABA"},
        {"AGGTAB",  "GXTXAYB"},
        {"ALGORITHM", "ALTRUISTIC"},
    };
    int count = (int)(sizeof pairs / sizeof pairs[0]);

    for (int p = 0; p < count; p++) {
        const char *a = pairs[p][0], *b = pairs[p][1];
        char *out = malloc(strlen(a) + 1);
        int len = lcs(a, b, out);
        printf("A = %-10s B = %-10s -> LCS length %d: \"%s\"\n", a, b, len, out);
        free(out);
    }
    return 0;
}
