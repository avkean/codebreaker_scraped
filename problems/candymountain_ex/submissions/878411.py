def can_cross(pebbles, K, X):
    last = -1  # start position (before index 0)

    for i in range(len(pebbles)):
        if pebbles[i] <= X:
            if i - last <= K:
                last = i

    # check if we can reach the end
    return len(pebbles) - last <= K


N, K = map(int, input().split())
pebbles = list(map(int, input().split()))

left, right = 0, max(pebbles)
ans = right

while left <= right:
    mid = (left + right) // 2
    if can_cross(pebbles, K, mid):
        ans = mid
        right = mid - 1
    else:
        left = mid + 1

print(ans)