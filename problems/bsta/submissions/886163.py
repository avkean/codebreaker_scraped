l,r=[int(e) for e in input().split()]
bs=bin(r-l)
print(r, len(bs)-2 if '1' in (bs[3:]) else len(bs)-3)