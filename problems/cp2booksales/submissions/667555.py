import sys
input = sys.stdin.readline

while True:
    try:
        n, s = map(int, input().split())
        l = list(map(int, input().split()))
        
        d, m, start, end = 0, float('inf'), 0, 0
        while end < n:
            d += l[end]
            end += 1
            while d >= s:
                m = min(m, end - start)
                d -= l[start]
                start += 1
        print(0 if m == float('inf') else m)
    except:
        break