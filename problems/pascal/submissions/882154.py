def fact(num):
    a=1
    for i in range(2,num+1):
        a*=i
    return a
dih=input().split()
c,r=map(int,dih)
c-=1
r-=1
print(int((fact(c))/((fact(r))*(fact(c-r)))))