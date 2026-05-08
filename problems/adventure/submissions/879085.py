s=input()
vert=abs(s.count('U')-s.count('D'))
hori=abs(s.count('L')-s.count('R'))
val=vert+hori
if val%2:
  print(-1)
else:
  print(val//2)