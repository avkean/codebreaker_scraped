n,h=[int(e) for e in input().split()]
p=[int(e) for e in input().split()]
count=0
grad=h//n
for i,ph in enumerate(p):
  count+=ph>=(i+1)*grad

if count>0:
  print(f"No\n{count}")
else:
  print("Yes")