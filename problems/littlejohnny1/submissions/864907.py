import sys
d=sys.stdin.read().split()
e=iter(d)
f={}
for _ in range(int(next(e))):
  a=next(e);b=next(e)
  if a=="1":
    c=int(next(e))
    try:
      f[b]+=c
    except:
      f[b]=c
  else:
    print(f[b])