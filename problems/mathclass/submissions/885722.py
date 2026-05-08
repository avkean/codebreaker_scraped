import math

A, B = map(int, input().split())
MOD = 10000000007
		
if A >= B:
    if A == 0 and B == 0:
        print("-1")
    else:
        print(pow(A, B, MOD))
else:
    print("-1")