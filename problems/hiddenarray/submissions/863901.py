import sys
import random

def solve():
    line = sys.stdin.read().split()
    if not line:
        return
    
    t = int(line[0])
    m = int(line[1])

    if t == 3:
        n = 9569
    else:
        n = 8881

    c_array = [str(64) for _ in range(n)]
    # for i in range(n//2, n):
    #     c_array[i]="0"

    d_array = [str(64) for _ in range(n)]
    if (t==1):
        d_array[0]="51"
    elif (t==2):
        d_array[0]="45"
    elif (t==3):
        d_array[1]="21"
    elif (t==4):
        c_array[0]="59"
    elif (t==5):
        d_array[0]="19"
    #d_array = [str(0) for _ in range(n)]
    sys.stdout.write(" ".join(c_array) + "\n")
    sys.stdout.write(" ".join(d_array) + "\n")

if __name__ == "__main__":
    solve()