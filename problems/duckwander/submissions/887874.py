n = int(input())
x = y = 0

for _ in range(n):
    d, k = input().split()
    k = int(k)
    if d == "UP": y += k
    if d == "DOWN": y -= k
    if d == "LEFT": x -= k
    if d == "RIGHT": x += k

print(x, y)
