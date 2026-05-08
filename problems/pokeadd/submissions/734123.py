x,y,b=map(int,input().split());r=m=1;R=0
while x or y:R+=((x%b+y%b)%b)*m;x//=b;y//=b;m*=10
print(R)
