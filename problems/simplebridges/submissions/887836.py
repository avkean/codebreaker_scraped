N, K, S, E = map(int, input().split())

if abs(E - S) % K == 0:
    print("Yes")
else:
    print("No")