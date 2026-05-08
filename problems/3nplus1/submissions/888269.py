n = int(input())
s = str(n) + ' '
while n != 1:
    if n%2 == 0:
        n = n // 2
    elif n%2 == 1:
        n = 3*n+1
    s = s + str(n) + ' '
    
print(s)