_, struct = input().split()

alist = input().split()

valids = 0

for item in alist:
    if len(item) == len(struct):
        if all((letter in "aeiouy" and convow == "V") or
               (letter not in "aeiouy" and convow == "C")
               for letter, convow in zip(item, struct)):
            valids += 1
                
print(valids)
