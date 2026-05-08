culprits = [1,2,3]
n = list(map(int,input().strip().split()))
for i in n:
	if i in culprits:
		culprits.remove(i)
	else:
		continue
if len(culprits) != 1:
	print(-1)
else:
	print(culprits[0])