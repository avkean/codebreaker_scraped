import sys
d=sys.stdin.read().split()
it=iter(d)
n=int(next(it))
m=int(next(it))
x=[0]*n
for i in range(m):
	a=int(next(it))
	b=int(next(it))
	x[a-1]+=1
	x[b-1]+=1
print(max(x))