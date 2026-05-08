f = input()
s, x = f.split(" ")
score = 0

while 1:
  if "mc" not in s:
    break
  else:
    score += int(x) * s.count("mc")
    s = s.replace("mc", "")
  
print(score)