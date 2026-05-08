n=int(input())
a=[int(e) for e in input().split()]
b=[int(e) for e in input().split()]
v=0
while a:
  i=0
  m=0
  for j,e in enumerate(b):
    if e>=m:
      m=e
      i=j
  v+=sum(a[:i+1])*m
  a=a[i+1:]
  b=b[i+1:]

print(v)