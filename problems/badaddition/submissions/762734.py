def add(x,y):
    x=str(x)[::-1]
    y=str(y)[::-1]
    ans=[]
    for i in range(max(len(x),len(y))):
        cur = int(x[i] if i<len(x) else 0) + int(y[i] if i<len(y) else 0)
        ans.append(cur)
    return int("".join(list(map(str,ans[::-1]))))
maxn = 10**5
digits = 5
mod=10**9+7
def mul(nxt0,m0,c0,nxt1,m1,c1):
    nxt2,m2,c2=[[0]*maxn for _ in range(3)]
    for i in range(maxn):
        nxt2[i] = nxt0[nxt1[i]]
        m2[i] = m0[nxt1[i]] * m1[i] % mod
        c2[i] = (m0[nxt1[i]] * c1[i] + c0[nxt1[i]]) % mod
    return (nxt2,m2,c2)
def exp(nxt,m,c,k):
    if k==1:
        return (nxt,m,c)
    if k&1:
        nxt1,m1,c1=exp(nxt,m,c,k-1)
        nxt2,m2,c2=mul(nxt,m,c,nxt1,m1,c1)
        return (nxt2,m2,c2)
    nxt1,m1,c1=exp(nxt,m,c,k//2)
    return mul(nxt1,m1,c1,nxt1,m1,c1)
n,k=list(map(int,input().split()))
nxt,m,c=[[0]*maxn for _ in range(3)]
for i in range(maxn):
    j = add(i,n)
    nxt[i]=j%maxn
    m[i]=pow(10,max(0,len(str(j))-digits),mod)
    c[i]=(j-m[i]*i)%mod
    if c[i]<0:
        c[i]+=mod
nxt1,m1,c1=exp(nxt,m,c,k)
print(c1[0])
# 19 -> 10x - 80