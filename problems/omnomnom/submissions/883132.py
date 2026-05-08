import sys
sys.setrecursionlimit(300000)

n = int(sys.stdin.readline())
tree = [[] for _ in range(n + 1)]

for _ in range(n - 1):
    a, b = map(int, sys.stdin.readline().split())
    tree[a].append(b)
    tree[b].append(a)

dp = [[0, 0] for _ in range(n + 1)]

def dfs(u, p):
    dp[u][0] = 0
    dp[u][1] = 1
    for v in tree[u]:
        if v != p:
            dfs(v, u)
            dp[u][0] += max(dp[v][0], dp[v][1])
            dp[u][1] += dp[v][0]

dfs(1, 0)
print(max(dp[1][0], dp[1][1]))