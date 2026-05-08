"""
https://codebreaker.xyz/problem/aoi_game
This checks for if dupes <= 2 then possible;
and afterwards if single dupe+1 is anyother number
"""
import sys
n = int(sys.stdin.readline())
for i in range(n):
    z = int(sys.stdin.readline())
    f = list(map(int, sys.stdin.readline().split()))
    h = set(f)
    if len(h) == len(f):
        # All numbers are unique
        print("Yes")
    elif len(h) +1 == len(f):
        #one set of duplicates
        dupe = sum(f)-sum(h)
        if (dupe+1) in h:
            print("No")
        else:
            print("Yes")
    else:
        print("No")