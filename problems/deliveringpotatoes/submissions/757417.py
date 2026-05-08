n,k=map(int,input().split())
x,y=[0]*(n+1),[0]*(n+1)
dp=[10**16]*(n+1)
for i in range(n+1):
    x[i],y[i]=map(int,input().split())
def dist(a,b):
    return abs(x[a]-x[b])+abs(y[a]-y[b])
dq=[(0,0)]
ptr=0
for i in range(1,n+1):
    while(dq[ptr][0] < i - k):
        ptr += 1
    dp[i]=min(dp[i],dq[ptr][1]+dist(0,i))
    if(i!=n):
        nw=dp[i]+dist(0,i+1)-dist(i,i+1)
        while(len(dq)>ptr and dq[-1][1]>nw):
            dq.pop()
        dq.append((i,nw))
print(dp[n]+sum([dist(i,i+1) for i in range(n)]))
