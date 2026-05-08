import sys
d=sys.stdin.read().split()
e=iter(d)
f={}
for _ in range(int(next(e))):
  a=next(e)
  try:
    f[a]+=1
  except:
    f[a]=1
c=0
for b in f:
  c+=min([2,f[b]])
print(c)