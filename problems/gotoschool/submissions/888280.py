n = int(input())
a = list(map(int, input().split()))

order = [0] * (n + 1)
for student in range(1, n + 1):
    position = a[student - 1] 
    order[position] = student
print(*[order[i] for i in range(1, n + 1)])