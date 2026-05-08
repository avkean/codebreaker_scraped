n=int(input())
s=input()
c=s.count('U')+1
for e in s.split('U'):
  c+=max(e.count('L'),e.count('R'))
print(c)