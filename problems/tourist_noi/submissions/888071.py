n,x,y=map(int,input().split())
testval=y//x
days=list(map(int,input().split()))
sum=0
for i in range(n):
    if testval<(days[i]):
        sum+=y
    else:
        sum+=x*days[i]
print(sum)