n = int(input())

stu = list(input().split())
a = {}

for i in range(1,n+1):
    a[stu[i-1]] = i


for i in range(1,n+1):
    print(a[str(i)], end=" ")    
    
