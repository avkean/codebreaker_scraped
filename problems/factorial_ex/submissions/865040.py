import math,sys
sys.set_int_max_str_digits(0)
d=sys.stdin.read().split()
e=iter(d)
x=int(next(e))
y=0
g=1
f=[]
cur=0
for i in range(x):
  f.append([int(next(e)),i])
f.sort()
for n,w in f:
  for k in range(cur+1, n+1):
      g*=k
  cur=n
  y+=(1+w)*g
print(y)
print("3de119d5da6822d1cb607213bc65d6323325aa09a8f3c38ef4f48578d55a16d5")