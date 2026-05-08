import math
from decimal import Decimal,getcontext
#getcontext().prec=30
t=int(input())
for x in range(t):
  g=input().split()
  a=float(g[0]);b=float(g[2]);c=g[1]
  if c=='$':print((a+b)/2)
  elif c=='|':
    a=Decimal(str(a));b=Decimal(str(b))
    i=(a*a+b*b).sqrt()
    print(i.quantize(Decimal('0.00')))
  else:
    b=Decimal(str(b))
    a=Decimal(str(a))
    d=Decimal(str(b*b-4*a*(a-b)))
    if d<0:print('No solution!')
    else:
      i=max(((-b+d.sqrt())/(Decimal('2.000000')*a)).quantize(Decimal('0.00')),((-b-d.sqrt())/(Decimal('2.000000')*a)).quantize(Decimal('0.00')))
      print(i if i else "0.00")