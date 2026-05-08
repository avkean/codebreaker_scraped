N = int(input())

print(N // 2, N % 2)

if N % 2 == 0:
    print(N // 2)
else:
    print(f"{N / 2:.1f}")