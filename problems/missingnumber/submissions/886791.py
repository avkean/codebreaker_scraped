n=int(input())
l=[int(e) for e in input().split()]
#lazy solution
print(list(set(range(1,n+1))-set(l))[0])