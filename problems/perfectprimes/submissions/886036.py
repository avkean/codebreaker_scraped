import bisect,sys
def prime(x):
  if x<2:return 0
  if x<4:return 1
  if x%2<1:return 0
  i=3
  while i<=x//i:
    if x%i<1:return 0
    i+=2
  return 1
l=[]
for m in range(7,99998):
  if'4'not in str(m)and'7'not in str(m):continue
  if prime(m):l.append(m)
d=list(map(int,sys.stdin.read().split()))[1:]
for e in d:
  print(bisect.bisect_right(l,e))