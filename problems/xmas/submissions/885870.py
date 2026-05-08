n=int(input())
l=[0]*n
for i in range(n):
  s=int(input())
  l[s-1]=str(i+1)
print('\n'.join(l))