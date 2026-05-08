import math
n = int(input().strip())
if n == 1:
    print(0)
else:
    print(math.ceil(math.log2(n)))
