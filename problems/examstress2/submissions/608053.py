def main():
    a = input().split()
    n = int(a[0])
    K = int(a[1])
    if n == 0:
        print("0 0")
        return
    w = list(map(int, input().split()))
    w.sort()
    r = 0
    s = 0
    for x in w:
        if 2 * (s + x) < (r + 1) * (2 * K + 1):
            s += x
            r += 1
    print(n - r, s)

main()
