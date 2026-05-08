n=int(input())
lights=[int(e) for e in input().split()]
maxChange=0
k=0
val=0
for i in range(n):
  val+=1 if lights[i] else -1
  if val>maxChange:
    maxChange=val
    k=i

if maxChange>0:
  for i in range(k+1):
    lights[i]=not lights[i]

print(lights.count(1))