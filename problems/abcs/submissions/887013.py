import sys
d=sys.stdin.read().split()[1:]
x=set()
for m in d:
  if m=='a'*len(m):
    x.add(len(m))
for j in range(1,999999):
  if j not in x:
  	print('a'*j)
  	exit(0)