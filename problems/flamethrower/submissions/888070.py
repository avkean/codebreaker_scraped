N,K = map(int,input().split())
L = input().split()
highestcost = 0
L2 = []
for i in range(N):
    L[i] = int(L[i])
for j in range(N - K + 1):
    for k in range(K):
        L2.append(L[k + j])
    if sum(L2) > highestcost:
        highestcost = sum(L2)
    L2 = []
print(highestcost)