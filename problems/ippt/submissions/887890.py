a, b, c = map(int, input().split())
d = a + b + c
if a == 0 or b == 0 or c == 0:
    print("FAIL")
elif d <= 60:
    print("FAIL")
elif d <= 74:
    print("PASS")
elif d <= 84:
    print("SILVER")
else:
    print("GOLD")
