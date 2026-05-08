import sys

a = int(input())
Yoshi = []
for i in range(a):
    Yoshi.append(input())
x = 0
while x != a - 1:
    B = Yoshi[x][-1]
    C = Yoshi[x+1][0]
    if str(B) != str(C):
        print("No")
        sys.exit()
    x = x + 1

print("Yes")