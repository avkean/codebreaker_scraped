import sys
d=map(int,sys.stdin.read().split())
i=iter(d)
n=next(i)
m=next(i)
a=[]
b=[]
c=0
for x in range(n):
  y=next(i)
  a.append(y)
  c+=y
for x in range(n):
  y=next(i)
  b.append((y-1)*a[x])
b.sort(reverse=1)
for x in b[:m]:
  c+=max(0,x)
print(c)