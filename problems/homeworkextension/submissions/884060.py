N, K = map(int,input().split())
YOSHI = list(map(int,input().split()))
MAGIKOOPA = list(map(int,input().split()))
C = []
Z = 0 
while Z != N:
    if MAGIKOOPA[Z] >= K:
        C.append(YOSHI[Z])
    Z = Z + 1

YOSHI = sum(C)

print(YOSHI)