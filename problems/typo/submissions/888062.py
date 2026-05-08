S = input()
T = input()

ok = S == T

for i in range(len(S) - 1):
    x = list(S)
    x[i], x[i + 1] = x[i + 1], x[i]
    
    if ''.join(x) == T:
        ok = True

print("Yes" if ok else "No")