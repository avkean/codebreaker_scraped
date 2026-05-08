n,k = map(int,input().split())
numberofgifts = 0
previousnumber = 0
for i in range(n):
    timing = int(input())
    if previousnumber - timing >= k and i >= 1:
        numberofgifts += 1
    previousnumber = timing
print(numberofgifts)