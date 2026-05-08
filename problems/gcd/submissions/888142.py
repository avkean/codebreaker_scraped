a , b = map(int , input(). split())
if a > b:
    while a and b != 0:
        a = a % b
        if a == 0:
            print(b)
        elif a != 0:
            b = b % a
            if b == 0:
                print(a)
        
elif b > a:
    while a and b != 0:
         b = b % a
         if b == 0:
            print(a)
         elif b != 0:
            a = a % b
            if a == 0:
                print(b)
         