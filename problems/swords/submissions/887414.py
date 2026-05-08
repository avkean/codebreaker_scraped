n=int(input())
swords=[]
for _ in range(n):
  a,b=[int(e) for e in input().split()]
  swords.append((a,b))
swords.sort(reverse=True)

useless=0
maxdef=0
for sword in swords:
  if maxdef>=sword[1]:
    useless+=1
  maxdef=max(maxdef,sword[1])

print(n-useless)