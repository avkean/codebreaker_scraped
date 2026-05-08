q = int(input().strip())
for x in range(q):
    n = input().strip()
    number = ["zero", "one", "two", "three", "four", "five", 'six', "seven", "eight", 'nine', 'ten']
    res = ""

    for x in range(len(n)):
        res += number[int(n[x])]+" "
    res=res.capitalize()
    print(res.strip())