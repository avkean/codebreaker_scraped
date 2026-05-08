import math,sys
x,y,z=map(int,sys.stdin.read().split())
m=math.lcm(x,y)
print(z//m)