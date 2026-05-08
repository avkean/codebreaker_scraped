n = int(input())
YOSHI = []
m = 0
Yoshi = []
for i in range(n):
    a, b = map(str, input().split())
    YOSHI.append(b)
    Yoshi.append(a)
for i in range (n):
    print(str(YOSHI[i]) + " " + str(Yoshi[i]))