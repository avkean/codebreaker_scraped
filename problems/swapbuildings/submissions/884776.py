n = int(input(""))
lst = list(map(int, input().split()))

count = [0] * (n+1)
for i in lst:
    count[i] +=1
total = n*(n-1)//2

b = 0
for f in count:
    b += f*(f-1)//2
print(total-b)