N, K = map(int, input().split())
trees = list(map(int, input().split()))

max_sum = 0
for length in range(1, K+1):
    # sliding window of size 'length'
    window_sum = sum(trees[:length])
    max_sum = max(max_sum, window_sum)
    for i in range(length, N):
        window_sum += trees[i] - trees[i-length]
        max_sum = max(max_sum, window_sum)

print(max_sum)
