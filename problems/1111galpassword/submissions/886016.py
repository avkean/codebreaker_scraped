import sys

input_data = sys.stdin.read().split()
N = int(input_data[0])

MOD = 998244353
a = b = c = d = e = 1

for _ in range(N - 1):
    a, b, c, d, e = (
        (a + b) % MOD,
        (a + b + c) % MOD,
        (b + c + d) % MOD,
        (c + d + e) % MOD,
        (2 * d + e) % MOD
    )
    
print((2 * (a + b + c + d) + e) % MOD)