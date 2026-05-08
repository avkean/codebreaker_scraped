from collections import deque

n = int(input())
smurf = list(map(int,input().split()))
final = deque([])

if not n%2:
    for i in range(n):
        if i%2:
            final.appendleft(smurf[i])
        else:
            final.append(smurf[i])
else:
    for i in range(n):
        if i%2:
            final.append(smurf[i])
        else:
            final.appendleft(smurf[i])

for smurf in final:
    print(smurf, end=" ")
