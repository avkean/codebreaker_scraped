N = int(input())
L = input().split()
for i in range(len(L)):
    L[i] = int(L[i])
if 0 in L or 1 in L or 2 in L or 3 in L or 4 in L or 5 in L or sum(L)//len(L) < 8:
    print('No')
else:
    print('Yes')