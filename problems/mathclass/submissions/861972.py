import math
a,b=map(int,input().split())
if a<b:
  print(-1)
else:
  if a==b and b==0:
    print(-1)
  else:
    print(pow(a,b,10000000007))