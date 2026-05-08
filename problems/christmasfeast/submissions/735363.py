n = int(input())
if(n & 1):
    print("Yes")
    print(" ".join(list(map(str,range(n-1,-1,-1)))))
else:
    print("No")