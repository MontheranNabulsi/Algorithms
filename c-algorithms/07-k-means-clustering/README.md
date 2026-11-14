# 07 · K-Means Clustering

**Category:** Artificial Intelligence · Unsupervised Machine Learning

## Question

Given `N` points in 2D and a number `K`, group the points into `K` clusters so that each point belongs to the cluster with the nearest centroid. Report the centroids, the members of each cluster, and the inertia (sum of squared errors).

## Example

```
15 points, K = 3
Cluster 0 centroid (1.30, 1.20)
Cluster 1 centroid (8.26, 8.52)
Cluster 2 centroid (1.32, 8.26)
Inertia (SSE): 6.42
```

## Approach

Lloyd's algorithm:
1. Initialize `K` centroids (here: deterministic farthest-point seeding, similar to K-Means++).
2. **Assign** each point to its nearest centroid.
3. **Update** each centroid to the mean of its assigned points.
4. Repeat until no assignment changes.

## Complexity

- **Time:** O(iterations · N · K)
- **Space:** O(N + K)

## Run

```bash
gcc -Wall -O2 solution.c -o solution -lm
./solution
```
