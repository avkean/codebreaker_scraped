a,b = [int(i) for i in input().split()]
c = [int(i) for i in input().split()]
d = [int(i) for i in input().split()]
e = 0

for i in range(a):
    if d[i] >= b:
        e+=c[i]
print(e)