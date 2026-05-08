n,m=map(int,input().split())
s=set(i+1 for i in range(n))
if m:
  a=set(map(int,input().split()))
  b=list(s.difference(a))
else:
  b=list(s)
if len(b)==0:
  print(0)
else:
  k=0
  h=len(b)
  if h%2:
    print((h+3)//2)
  else:
    print(h//2)
  while k<=h-4:
    print(b[k],b[k+1])
    k+=2
  if k==h-2:
    print(b[k],b[k+1])
  else:
    print(b[k],b[k+1])
    print(b[k+1],b[k+2])
    print(b[k],b[k+2])