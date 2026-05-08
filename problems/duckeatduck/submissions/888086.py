seconds = 0
N = int(input())
while N > 1:
    if N%2 == 0:
        N = N//2
    else:
        N = N//2 + 1
    seconds += 1
print(seconds)