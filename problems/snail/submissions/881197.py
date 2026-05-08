import sys
h,n=map(int,input().split())
a = list(map(int,input().split()))
sim = [0]*(2*n+1)
cur = 0
larg = 0
for i in range(2*n):
    cur += a[i%n]
    if (cur < 0): cur = 0
    sim[i] = cur
    if (cur >= h):
        print(i//n,i%n)
        sys.exit()
daytotal = sum(a)
if (daytotal<=0):
    print(-1, -1)
    sys.exit()


bestday = 10**50
bestphase = -1
for i in range(n):
	cur = sim[i+n]
	if (cur >= h): continue #nothing to do already
	totalday = (h-cur-1)//daytotal+2
	if (totalday < bestday):
	    bestday = totalday
	    bestphase = i
	elif (totalday == bestday):
	    bestphase = min(bestphase, i)
print(bestday, bestphase)
