import sys
s=sys.stdin.read().strip()
t={}
for x in range(len(s)):
  if s[x] not in t:
    t[s[x]]=[1,x]
  else:
    t[s[x]][0]+=1
for y in t:
  z=t[y]
  if z[0]==1:
    print(z[1]+1)