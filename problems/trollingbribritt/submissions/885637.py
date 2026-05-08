import sys

sys.stdin.readline()
q, p = [], 0

for s in sys.stdin:
    c = s.split()
    if c:
        if c[0] == '1':
            q.append(c[1])
        elif c[0] == '2':
            p += p < len(q)
        else:
            x = p + int(c[1]) - 1
            print(q[x] if x < len(q) else -1)