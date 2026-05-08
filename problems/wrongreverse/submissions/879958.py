n=int(input())
arr = list(map(int, input().split()))
flag=-100
for i in range(0,int(n/2)):
    if arr[i]!=arr[n-1-i]:
        flag=-1
        
if flag ==-1:
    print(flag)
else:
    for i in range(0,int(n/2)):
        arr[i]=2
    for i in arr:
        print(i,end=' ')