/*
 * Problem 07 - K-Means Clustering (AI / Machine Learning: unsupervised)
 *
 * Given N points in 2D and a number K, group the points into K clusters
 * so that each point belongs to the cluster with the nearest centroid.
 *
 * Lloyd's algorithm:
 *   1. Initialize K centroids (here: K-Means++ style, deterministic
 *      "farthest point" seeding so the output is reproducible).
 *   2. Assignment step: assign each point to its nearest centroid.
 *   3. Update step: move each centroid to the mean of its points.
 *   4. Repeat 2-3 until assignments stop changing.
 *
 * Time:  O(iterations * N * K)
 * Space: O(N + K)
 *
 * Build: gcc -Wall -O2 solution.c -o solution -lm
 */
#include <stdio.h>
#include <float.h>
#include <math.h>

#define N 15
#define K 3
#define MAX_ITER 100

typedef struct { double x, y; } Point;

static double dist2(Point a, Point b)
{
    double dx = a.x - b.x, dy = a.y - b.y;
    return dx * dx + dy * dy;
}

int main(void)
{
    Point pts[N] = {
        {1.0, 1.2}, {1.5, 1.8}, {0.8, 0.6}, {1.2, 0.9}, {2.0, 1.5},   /* group A */
        {8.0, 8.5}, {8.5, 7.8}, {7.6, 8.2}, {9.0, 9.1}, {8.2, 9.0},   /* group B */
        {1.0, 8.0}, {1.6, 8.6}, {0.7, 7.5}, {2.0, 8.2}, {1.3, 9.0},   /* group C */
    };
    Point cent[K];
    int label[N];

    /* --- deterministic farthest-point initialization --- */
    cent[0] = pts[0];
    for (int k = 1; k < K; k++) {
        int far = 0;
        double far_d = -1.0;
        for (int i = 0; i < N; i++) {
            double nearest = DBL_MAX;
            for (int j = 0; j < k; j++) {
                double d = dist2(pts[i], cent[j]);
                if (d < nearest) nearest = d;
            }
            if (nearest > far_d) { far_d = nearest; far = i; }
        }
        cent[k] = pts[far];
    }

    for (int i = 0; i < N; i++) label[i] = -1;

    int iter;
    for (iter = 1; iter <= MAX_ITER; iter++) {
        /* assignment step */
        int changed = 0;
        for (int i = 0; i < N; i++) {
            int best = 0;
            double bd = dist2(pts[i], cent[0]);
            for (int k = 1; k < K; k++) {
                double d = dist2(pts[i], cent[k]);
                if (d < bd) { bd = d; best = k; }
            }
            if (label[i] != best) { label[i] = best; changed = 1; }
        }
        if (!changed) break;

        /* update step */
        double sx[K] = {0}, sy[K] = {0};
        int cnt[K] = {0};
        for (int i = 0; i < N; i++) {
            sx[label[i]] += pts[i].x;
            sy[label[i]] += pts[i].y;
            cnt[label[i]]++;
        }
        for (int k = 0; k < K; k++)
            if (cnt[k] > 0) { cent[k].x = sx[k] / cnt[k]; cent[k].y = sy[k] / cnt[k]; }
    }

    /* inertia = sum of squared distances to assigned centroid */
    double inertia = 0.0;
    for (int i = 0; i < N; i++) inertia += dist2(pts[i], cent[label[i]]);

    printf("Converged after %d iteration(s)\n", iter);
    printf("Inertia (SSE): %.4f\n\n", inertia);
    for (int k = 0; k < K; k++) {
        printf("Cluster %d  centroid (%.2f, %.2f)  points:", k, cent[k].x, cent[k].y);
        for (int i = 0; i < N; i++)
            if (label[i] == k) printf(" (%.1f,%.1f)", pts[i].x, pts[i].y);
        printf("\n");
    }
    printf("\nRMS distance to centroid: %.4f\n", sqrt(inertia / N));
    return 0;
}
