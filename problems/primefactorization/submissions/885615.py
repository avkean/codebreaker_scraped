from math import floor, sqrt
n=int(input())
for f in range(2,floor(sqrt(n))+1):
  pow=0
  while n%f==0:
    pow+=1
    n//=f
  if pow>0:
    print(f"{f}^{pow}")
  
if n!=1:
  print(f"{n}^1")