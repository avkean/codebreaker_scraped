n=int(input())
num1=0
num2=1
if n==1:
  print(num1)
else:
  for _ in range(n-2):
    tmp=num1+num2
    num1=num2
    num2=tmp
  print(num2)