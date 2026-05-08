import sys
sys.setrecursionlimit(1000000)

d = []

def p(l1, r1, l2, r2, i=None, j=None, r=None):
    if r is None:
        r = []
        i, j = l1, l2
    if i >= r1:
        d[l1:r2] = r + d[j:r2]
        return
    if j >= r2:
        d[l1:r2] = r + d[i:r1]
        return
    if int(d[j]) < int(d[i]):
        p(l1, r1, l2, r2, i, j + 1, r + [d[j]])
        return
    p(l1, r1, l2, r2, i + 1, j, r + [d[i]])


def jjj(l, r):
    if r - l <= 1:
        return
    n = (l + r) // 2
    jjj(l, n)
    jjj(n, r)
    p(l, n, n, r)


input()
d = input().split()
jjj(0, len(d))
print(" ".join(d))
