c=int(input())
a=[int(e) for e in input().split()]
mina=min(a)
print(mina*c+c-a.count(mina))