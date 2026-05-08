n = int(input())
if n <= 2:
    print(*range(1,n+1))
    exit(0)
a = [[0]*i+list(map(int,input().split())) for i in range(n)]
b = [0]*n
l, r = 0, n-1
while a[l][r] == a[l][r-1]:
    r -= 1
while a[l][r] == a[l+1][r]:
    l += 1
b[l], b[r] = 1, 1
b[l+1] = (a[l][l+1] == 2)
b[r-1] = (a[r-1][r] == 2)
for i in range(l+2,r-1):
    lft = (a[l][i-1] > a[l+1][i-1])
    rgt = (a[i+1][r] > a[i+1][r-1])
    if lft:
        b[i] = (a[l][i] > a[l][i-1])
    elif rgt:
        b[i] = (a[i][r] > a[i+1][r])
    elif (a[l][i] > a[l][i-1]) == (a[i][r] > a[i+1][r]):
        b[i] = 1
    elif a[l][i] > a[l][i-1] == a[l+1][i] == a[l+1][i-1]:
        b[i] = 1
    elif a[i][r] > a[i+1][r] == a[i][r-1] == a[i+1][r-1]:
        b[i] = 1
    else:
        b[i] = 0
print(*[i+1 for i in range(n) if b[i]])
