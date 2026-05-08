def solve():
    i=int(input())
    m=0;M=10**51
    while m<=M:
        a=(m+M)//2
        if a*a==i:
            print(a)
            return
        elif a*a<i:
            m=a+1
        else:
            M=a-1
solve()