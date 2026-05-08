n = int(input())
s = input()

x = set()
for i, c in enumerate(s, 1):
    x.add(c)
    if len(x) == 3:
        print(i)
        break

