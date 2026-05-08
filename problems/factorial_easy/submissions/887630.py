MOD = 1000000007

n = int(input())

def fac(n):
    r = 1
    for i in range(2, n + 1):
        r = (r * i) % MOD
    return r

print(fac(n))