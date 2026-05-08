s = list(map(int, input().split()))

s.sort()
total = sum(s[1:])+100
print(total)