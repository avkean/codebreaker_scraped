import sys
n=int(input())
s=set()
for _ in range(n):
  i=sys.stdin.readline()
  if i not in s:
    print("YES")
    s.add(i)
  else:
    print("NO")