N = int(input())

total_minutes = 0
total_seconds = 0
for _ in range(N):
    Mi, Si = map(int, input().split())
    total_minutes += Mi
    total_seconds += Si

total_minutes += total_seconds // 60
total_seconds = total_seconds % 60

print(total_minutes, total_seconds)