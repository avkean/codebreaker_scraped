n = int(input())
mylist = []
for i in range (1,n+1):
    a,b,c = map(int,input().split())
    if 2*b>=c:
        ans= (a//2)*c+(a%2)*b
        mylist.append(ans)
    else:
        ans = a*b
        mylist.append(ans)
for x in range (len(mylist)):
    print (mylist[x]) 