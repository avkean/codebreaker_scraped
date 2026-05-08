n = int(input())
P = list(map(int, input().split()))
S = list(map(int, input().split()))

arr = sorted(zip(S, P))  # sort by size

prefix = 0
ans = 0

i = 0
while i < n:
    j = i
    group_sum = 0
    group_max = 0
    s_val = arr[i][0]

    while j < n and arr[j][0] == s_val:
        group_sum += arr[j][1]
        group_max = max(group_max, arr[j][1])
        j += 1

    ans = max(ans, prefix + group_max)
    prefix += group_sum

    i = j

print(ans)