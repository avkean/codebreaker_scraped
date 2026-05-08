n=int(input())
a=[int(e) for e in input().split()]
e=0
o=0
for el in a:
  m2=el%2
  e+=1-m2
  o+=m2

print(o,e)