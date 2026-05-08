A = int(input())
YOSHI = 0
Yoshi = 0

for i in range (A):
    a, b = map(int, input().split())
    YOSHI = a + YOSHI + ((Yoshi + b) // 60)
    Yoshi = (Yoshi + b) % 60
    

print(str(f"{YOSHI:02d}") + " " + str(f"{Yoshi:02d}"))