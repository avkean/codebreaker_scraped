import sys
sys.setrecursionlimit(10**7)

a = input().split()
b = int(a[0])
c = int(a[1])

d = []
for i in range(b):
    d.append(int(input()))

store = {}

def dp(x):
    if x in store:
        return store[x]

    if x == 0:
        return 0

    t = []

    for coin in d:
        if x - coin >= 0:
            res = dp(x - coin)
            if res != -1:
                t.append(res + 1)

    if not t:
        store[x] = -1
    else:
        store[x] = min(t)

    return store[x]

print(dp(c))
			
		