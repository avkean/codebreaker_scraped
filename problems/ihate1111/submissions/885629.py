for _ in range(int(input())):
    x = int(input())
    print("YES" if x >= 111 * (x % 11) else "NO")