_ = int(input())
text = input()

counter = 0

for i in range(_):
    if i == 0 or _ == i+1:
        continue
    else:
        if text[i] == "." and text[i-1] == "#" and text[i+1] == "#":
            counter += 1

print(counter)