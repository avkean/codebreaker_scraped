n, d = map(int,input().split())
c = n % d
e = n // d
if c == 0:
    print(e)
else:
    print(e+1)