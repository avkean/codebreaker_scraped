firstin = input().split()
N = int(firstin[0])
M = int(firstin[1])
K = int(firstin[2])

rows = set()
cols = set()

for _ in range(K):
    line = input().split()
    x = int(line[0])
    y = int(line[1])
    rows.add(x)
    cols.add(y)

safe_rows = N - len(rows)
safe_cols = M - len(cols)

print(safe_rows * safe_cols)
