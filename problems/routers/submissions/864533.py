l, n = map(int, input().split())

intervals = []
for _ in range(n):
    a, r = map(int, input().split())
    intervals.append((a - r, a + r))

intervals.sort()

ans = 0
cur = 0
i = 0
best = 0

while cur < l:
    found = False

    while i < n and intervals[i][0] <= cur:
        best = max(best, intervals[i][1])
        i += 1
        found = True

    if best <= cur:
        print(-1)
        break

    ans += 1
    cur = best
else:
    print(ans)