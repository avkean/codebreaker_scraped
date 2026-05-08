AllInput = input().split()
N = int(AllInput[0])
M = int(AllInput[1])
odds = 0
evens = 0
for i in range(N):
    submit = input()
    tally = 0
    for i in range(M):
        entry = submit[i]
        tally += int(entry)
    if(tally%2 == 0):
        evens += 1
    else:
        odds += 1
print(odds*evens)
