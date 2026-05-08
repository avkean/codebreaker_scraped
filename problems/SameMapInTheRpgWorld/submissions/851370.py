import sys
h,w = map(int, input().split())
lista = []
listb = []
for i in range(h):
    lista.append(input())
for i in range(h):
    listb.append(input())
if (lista==listb):
    print("Yes")
    sys.exit()
else:
    for k in range(h):    
        for i in range(w):
            for j in range(h):
                listb[j] = listb[j][1:]+listb[j][0:1]
            if listb == lista:
                print("Yes")
                sys.exit()
        b = listb.pop()
        listb.insert(0,b)
print("No")