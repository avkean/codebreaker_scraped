N , T = map(int,input().split())
a = 1
TotalSways = 0
for i in range(N):
    TotalSways= TotalSways + T//a
    a = a+1
print(TotalSways) 