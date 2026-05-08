import decimal
decimal.getcontext().prec = 10**6
decimal.getcontext().Emax = 10**6
#decimal.getcontext().Emin = -10**6
maxn = 40001
cnt = [0] * maxn
for _ in range(int(input())):
    cnt[int(input())] += (_ + 1)
def dnc(l,r):
    if(l == r):
        return map(decimal.Decimal,(l,l*cnt[l]))
    m = (l + r) // 2
    f0, g0 = dnc(l,m)
    f1, g1 = dnc(m+1,r)
    return f0*f1,g0+f0*g1
print(dnc(1,maxn-1)[1])