n=int(input())
l=list(input())
dp=[-2 if l[0]=='M' else int(l[0])]
m=0
for i in range(1,n):
  li=-2 if l[i]=='M' else int(l[i])
  dp.append(max(dp[i-1]+li,li))
  m=max(m,dp[-1])

print(m)