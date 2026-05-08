n,m=map(int,input().split())
x = list(map(int,input().split()))
ans = 0
for i in range(n):
	for j in range (i+1,n):
		for k in range(j+1,n):
			ans += x[i]*(j-i)*x[j]*(k-j)*x[k]*(k-i)
print(ans%m)