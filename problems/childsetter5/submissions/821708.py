import sys
input = sys.stdin.readline
N, M = map(int, input().split())
C1 = list(map(int, input().split()))
B1 = list(map(int, input().split()))
C2 = list(map(int, input().split()))
B2 = list(map(int, input().split()))
low = 0
high = 1000000000
while low < high:
    mid = (low + high) // 2
    m1 = 10**30
    for i in range(N):
        v = C1[i] * 1000000000 - mid * B1[i]
        if v < m1:
            m1 = v
    m2 = 10**30
    for j in range(M):
        v = C2[j] * 1000000000 - mid * B2[j]
        if v < m2:
            m2 = v
    if m1 + m2 <= 0:
        high = mid
    else:
        low = mid + 1
print(low)