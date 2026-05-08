a, b = map(int,input().split())
c = 0
YOSHI = list(map(int,input().split()))
YOSHI.sort(reverse = True)
print(YOSHI[b - 1])
