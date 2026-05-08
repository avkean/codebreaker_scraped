n = int(input())

gifts = []
for i in range(n):
    curr = int(input())
    gifts.append([curr,i+1])

gifts.sort()
for gift in gifts:
    print(gift[1])
