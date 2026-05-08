n,k=[int(e) for e in input().split()]
a=input().split()
if k%2:
  print(' '.join(a[::-1]))
else:
  print(' '.join(a))