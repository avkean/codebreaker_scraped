n,d=[int(e) for e in input().split()]
s=[int(e) for e in input().split()]
s[s.index(max(s))]+=d
print(sum(e**2 for e in s))