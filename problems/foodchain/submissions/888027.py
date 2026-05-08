mod = 10**9 + 9
A, B, C, D, E = map(int, input().split())
result = (A * B % mod) * (C % mod) % mod
results = (result * D % mod) * (E % mod) % mod
print(results)