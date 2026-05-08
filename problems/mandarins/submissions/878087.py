N, K = map(int,input().split())
if K <= 0:
    print ("1")
else:
    Y = K + 1
    ANS = pow(Y, N, 1000000007)
    print(ANS)