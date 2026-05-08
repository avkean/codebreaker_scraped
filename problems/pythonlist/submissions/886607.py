n = int(input())
Yoshi =[]
SMW2 = []
for i in range(n):
    YOSHI = list(map(int, input().split()))
    if YOSHI [0] == 1:
        Yoshi.append(YOSHI[1])
        
    else:
        if len(Yoshi) > 0:
            SMW2.append(Yoshi[-1])
            Yoshi.pop()
        else:
            SMW2.append("Empty")
print(*SMW2, sep='\n')