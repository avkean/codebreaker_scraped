n, q = map(int,input().split())
a = [abs(int(x)) for x in input().split()]
x, d = [0] * n, [0] * n
for i in range(n-1):
    u, v = map(int,input().split())
    u, v = u-1, v-1
    x[u] ^= v
    x[v] ^= u
    d[u] += 1
    d[v] += 1
d[0] = -1
o = []
h, j = [0] * n, [0] * n
pre, sub = [0] * n, [1] * n
for i in range(n):
    while(d[i] == 1):
        x[x[i]] ^= i
        d[i] -= 1
        d[x[i]] -= 1
        sub[x[i]] += sub[i]
        o.append(i)
        i = x[i]
pre = [i for i in sub]
for i in o[::-1]:
    h[i] = h[x[i]] + 1
    j[i] = (j[j[x[i]]] if h[j[j[x[i]]]]+h[x[i]]==2*h[j[x[i]]] else x[i])
    pre[i], pre[x[i]] = pre[x[i]], pre[x[i]] - pre[i]
pre = [i-1 for i in pre]
def lca(u,v):
    if h[u]>h[v]:
        u,v=v,u
    while h[v]>h[u]:
        v = (x[v] if h[j[v]] < h[u] else j[v])
    while u != v:
        if j[u] == j[v]:
            u, v = x[u], x[v]
        else:
            u, v = j[u], j[v]
    return u
fw = [0] * (n+1)
def up(p,v):
    p += 1
    while p <= n:
        fw[p] += v
        p += p & -p
def qry(p):
    ans = 0
    p += 1
    while p:
        ans += fw[p]
        p -= p & -p
    return ans
for i in range(n):
    up(pre[i],a[i])
    up(pre[i]+sub[i],-a[i])
for _ in range(q):
    t, u, v = map(int,input().split())
    if t==1:
        u -= 1
        delta = abs(v) - a[u]
        a[u] = abs(v)
        up(pre[u],delta)
        up(pre[u]+sub[u],-delta)
    else:
        u -= 1
        v -= 1
        l = lca(u, v)
        print(2 * (qry(pre[u]) + qry(pre[v]) - 2 * qry(pre[l]) + a[l]) - a[u] - a[v])
