MOD = 1000000007

N = int(input())

factorial = 1
for i in range(1, N + 1):
    factorial = (factorial * i) % MOD

print(factorial)