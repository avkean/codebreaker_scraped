line1 = input().split()
n = int(line1[0])
s = line1[1]

words = input().split()
vowels = "aeiouy"

ans = 0

for word in words:
    if len(word) != len(s):
        continue
        
    is_valid = True
    
    for i in range(len(word)):
        if s[i] == 'V' and word[i] not in vowels:
            is_valid = False
            break
            
        if s[i] == 'C' and word[i] in vowels:
            is_valid = False
            break
            
    if is_valid:
        ans += 1

print(ans)