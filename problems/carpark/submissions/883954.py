amogus = input().split()
a = int(amogus[0])
b = int(amogus[1])
skibidi = input().split()
positions = []
intervals = []
ans = 0
for i in range(a):
    car = int(skibidi[i])
    if car == 1:
        positions.append(i+1)
for i in range(len(positions)-1):
    intervals.append(positions[i+1]-positions[i])
intervals.sort()
merge = 0
for i in range(len(positions)-b):
    merge += intervals[i] - 1
ans = merge+len(positions)
print(ans)