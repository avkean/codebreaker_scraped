a, b = map(int, input().split())
Yoshi = list(map(int, input().split()))
Yoshi.sort()
Yoshi[-1] = Yoshi[-1] + b
YOSHI = [x**2 for x in Yoshi]
print(sum(YOSHI))