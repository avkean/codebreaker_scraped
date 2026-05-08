import math
n, m = map(int,input().split())
def floorsum(n,x,y):
	if(x >= y):
		return floorsum(n,x%y,y) + (x//y)*n*(n+1)//2
	if(x == 0):
		return 0
	t = (n * x) // y
	return t * n + (n // y) - floorsum(t,y,x)
def modsum(n,x,y):
	g = math.gcd(x,y)
	return x * n * (n + 1) // 2 - y * floorsum(n,x//g,y//g)
ans = n * (n + 3) * m // 2
for i in range(47):
	if(m&(1<<i)):
		ans -= 2 * (modsum(n,m,2<<i) - modsum(n,m,1<<i))
print(ans%(10**9+7))