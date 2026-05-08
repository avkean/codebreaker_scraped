import sys
input = sys.stdin.readline

MOD = 998244353 # 1e9+7

############ ---- Input Functions ---- ############
def inp():
    return(int(input()))
def inlt():
    return(list(map(int,input().split())))
def insr():
    s = input()
    return(list(s[:len(s) - 1]))
def invr():
    return(map(int,input().split()))

####################################################

def solve():
    n = inp()
    a = inlt()
    a.sort()
    for i in range(1, n):
        if a[i] > a[i - 1]:
            a[i] += 1
        else:
            return "NO"

    return "YES"


def main():
    print(solve())

main()