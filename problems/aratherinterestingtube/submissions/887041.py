n = int(input())
YOSHI = []
for i in range(n):
    Yoshi = list(map(int, input().split()))
    p = Yoshi [0]
    if p == 1:
        YOSHI.append(Yoshi[1])
    elif p == 2:
        YOSHI.insert(0, Yoshi[1])
    elif p == 3:
        YOSHI.pop()
    else:
        YOSHI.pop(0)
print(*YOSHI)