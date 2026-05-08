import sys

def solve():
    data = sys.stdin.read().split()
    if not data:
        return
    
    n = int(data[0])
    m = int(data[1])
    
    if n % m == 0:
        val = str(n // m)
        sys.stdout.write(" ".join([val] * n) + "\n")
    else:
        c1 = m - 1
        cy = n - c1
        y = str(n - m + 1)
        res = ["1"] * c1 + [y] * cy
        sys.stdout.write(" ".join(res) + "\n")

if __name__ == "__main__":
    solve()