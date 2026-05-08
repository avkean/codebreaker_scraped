n = int(input())
result = 0
for i in range(n):
    h, w = map(int, input().split())
    if h*w > result:
        result = h*w
        
print(result)