n=int(input())
m=int(input())
whatdiscalled=[[] for _ in range(n)]
for _ in range(m):
  a,b=[int(e) for e in input().split()]
  whatdiscalled[b-1].append(a-1)
  whatdiscalled[a-1].append(b-1)

s=set()
for direct in whatdiscalled[0]:
  s.add(direct)
  s.update(whatdiscalled[direct])

if 0 in s:
  s.remove(0)
print(len(s))