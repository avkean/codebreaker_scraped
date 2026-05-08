A = int(input())
YOSHI = []

N = 0
for i in range(A):
    a = str(input())
    YOSHI.append(a)
    
YOSHI.sort(key=len, reverse = True)
print(*YOSHI, sep="\n")