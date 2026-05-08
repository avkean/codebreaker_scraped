a = list(map(int,input().strip().split()))
for i in range(a[0],a[1]+1):
  if str(i) == str(i)[::-1]:
    print("Palindrome!")
  else:
    print(i)