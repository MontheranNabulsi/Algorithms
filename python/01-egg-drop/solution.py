def min_drops(N: int, M: int) -> int:
    """
    Return the minimum number of ball drops needed to determine
    the critical floor in a building with N floors and M balls.
    """
    # dp[j] = max floors that can be tested with current i balls and j drops
    dp = [0] * (N + 1)          # we only need up to N drops in worst case
    drops = 0

    while dp[M] < N:            # keep looping until we can cover N floors
        drops += 1
        # update dp from high to low so we use the previous row’s values
        for i in range(M, 0, -1):
            dp[i] = dp[i] + dp[i-1] + 1

    return drops


if __name__ == "__main__":
    for n, m in [(10, 1), (10, 2), (36, 2), (100, 2), (100, 3)]:
        print(f"N={n:>3} floors, M={m} balls -> {min_drops(n, m)} drops")
