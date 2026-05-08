#even: color RBRBRBRBRBRB
x = int(input())
if (x%4==0): print(0)
elif (x%4==2): print(-1)
else:
    #1,2,...,x//2+1 to B
    y=x//2+1
    print(int(x*(x+1)//2-y*(y+1)))

