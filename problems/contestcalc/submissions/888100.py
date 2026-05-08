n = int(input())

score = {}

for i in range(n):
    currN,currS = list(input().split())
    score[currN] = int(currS)

c = int(input())

tot = 0
for i in range(c):
    tot += score[input()]
    
    
print(tot//c)
