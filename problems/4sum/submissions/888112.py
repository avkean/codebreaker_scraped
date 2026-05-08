a,b,c,d = map(int, input().split())
alist, blist, clist, dlist = [0]*a, [0]*b, [0]*c, [0]*d

for i in range(a):
    alist[i] = int(input())
                 
for j in range(b):
    blist[j] = int(input())
                 
for k in range(c):
    clist[k] = int(input())
                 
for l in range(d):
    dlist[l] = int(input())

alist, blist, clist, dlist = map(sorted, [alist, blist, clist, dlist])

tup_ab, tup_cd = [], []

for a in alist:
    for b in blist:
        temp = (a+b, a, b)
        tup_ab.append(temp)
for c in clist:
    for d in dlist:
        temp = (c+d, c, d)
        tup_cd.append(temp)

tup_ab.sort()
tup_cd.sort(reverse=True)

ab = 0
cd = 0

while True:
    sum = tup_ab[ab][0] + tup_cd[cd][0]
    if sum == 0:
        print(tup_ab[ab][1], tup_ab[ab][2], tup_cd[cd][1], tup_cd[cd][2])
        break
    elif sum < 0:
        ab += 1
    else:
        cd += 1