from math import lcm
a,b,n=map(int,input().split())
print(n//lcm(a,b))