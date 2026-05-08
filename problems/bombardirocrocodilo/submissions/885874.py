planes=[int(e) for e in input().split()]
for i,p in enumerate(planes):
  if p%2:
    print(i+1)
    break