n = int(input().strip())

count_chugga = 0
for _ in range(n):
    word = input().strip()
    if word == "chugga":
        count_chugga += 1

if count_chugga % 2 == 0:
    print("CHOO choo")
else:
    print("choo CHOO")
