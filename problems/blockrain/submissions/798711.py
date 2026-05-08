import itertools
def main():
    n, x = map(int,input().split())
    a = list(map(int,input().split()))
    b = [i for i in a]
    p = list(itertools.accumulate(a,max,initial=0))
    pts = [(10**37,10**36),(10**36,10**36)]
    ptr = 0
    lazy=0
    for i in range(n-1,-1,-1):
        pmax = p[i]
        cur = a[i]
        if cur >= pmax:
            pts.append((~lazy,cur))
        while cur < pmax:
            t1, v1 = pts[-1]
            t2, v2 = pts[-2]
            if cur + (v1 - pmax) * (t2 - t1) >= pmax:
                tpmax = t1 + (pmax - cur + v1 - pmax - 1) // (v1 - pmax)
                if tpmax == v2:
                    pts.pop()
                else:
                    pts[-1] = (tpmax,v1)
                pts.append((tpmax-1,cur+(v1-pmax)*(tpmax-t1)))
                if t1 + lazy <= x <= tpmax + lazy:
                    b[i] = cur + (v1 - pmax) * (x - t1 - lazy)
                break
            else:
                if t1 + lazy <= x <= t2 + lazy:
                    b[i] = cur + (v1 - pmax) * (x - t1 - lazy)
                cur += (v1 - pmax) * (t2 - t1)
                pts.pop()
        lazy += 1
        if x >= pts[-1][0] + lazy:
            ptr = min(ptr,len(pts)-1)
            while pts[ptr][0] > x - lazy:
                ptr += 1
            b[i] = pts[ptr][1]
    print(*b)
main()
