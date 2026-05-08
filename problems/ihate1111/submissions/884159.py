#main idea is that 111 is 1 mod 11
#which means e.g. any number that is 1 mod 11 will be YES if above 111
#any number that is 2 mod 11 will be YES if above 222 etc
#and 1111, 11111 etc dont matter since 1110<1111, 
#and all numbers above that are guaranteed to be possible anyway
#i love this question
n=int(input())
for _ in range(n):
  v=int(input())
  if v>=111*(v%11):
    print("YES")
  else:
    print("NO")