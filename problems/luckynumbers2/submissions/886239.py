def lucky(n):
  return n not in [1,2,3,5,6,9,10,13,17] #hehe

t=int(input())
for n in input().split():
  print("Lucky" if lucky(int(n)) else "Unlucky")