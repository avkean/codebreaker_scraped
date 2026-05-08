def can_split(arr, M, max_sum):
    groups = 1
    current = 0
    
    for x in arr:
        if current + x <= max_sum:
            current += x
        else:
            groups += 1
            current = x
    
    return groups <= M


N, M = map(int, input().split())
arr = list(map(int, input().split()))

left = max(arr)
right = sum(arr)
answer = right

while left <= right:
    mid = (left + right) // 2
    
    if can_split(arr, M, mid):
        answer = mid
        right = mid - 1
    else:
        left = mid + 1

print(answer)