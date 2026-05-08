n, b = input().split(" ")
n, b = int(n), int(b)

dus = input().split(" ")
req = [int(dus[0])]
for i in range(len(dus[1:])):
    req.append(req[i]+int(dus[i+1]))
x = [int(i) for i in input().split(" ")]
for i in x:
    print(req[i-1])
