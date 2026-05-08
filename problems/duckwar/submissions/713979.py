import sys

input = sys.stdin.read
data = input().split()


T = int(data[0])
K = int(data[1])
U = int(data[2])

a = -U
b = T * U - K
c = T * K

x1 = int(-b / (2 * a))
x2 = x1 + 1
x3 = x1 - 1
y1 = a * pow(x1, 2) + b * x1 + c
y2 = a * pow(x2, 2) + b * x2 + c
y3 = a * pow(x3, 2) + b * x3 + c

maxTanks = max(y1, y2, y3)
if T == 1:
    print(K)
elif x1 > T:
    print(a * pow(T, 2) + b * T + c)
elif x1 < 0:
    print(c)
else:
    print(maxTanks % (10 ** 9 + 7))