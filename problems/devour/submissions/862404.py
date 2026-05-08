x=list(map(int,input().split()))
h=list(map(int,input().split()))
n=x[0]
for i in range(x[0]):
    if h[i]<=i-(x[0]-n):
        n-=1
print(n)