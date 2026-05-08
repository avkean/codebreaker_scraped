import math
import cmath

s = input().replace("^", "**").replace(" ", "")
a = ""
for b in s:
  if len(a) > 0 and a[-1] in ")!ie" and b in "(0123456789ie":
    a += "*"
    if b == "e":
      a += "1"
    elif b == "i":
      a += "[0, 1)"
    else:
      a += b
  elif len(a) > 0 and a[-1] not in "+-*/(" and b == "(":
    a += "*("
  elif b in "ie":
    if len(a) > 0 and a[-1] in "0123456789)!ie":
      if b == "e":
        a += "*1"
      else:
        a += "*[0, 1)"
    else:
      if b == "e":
        a += "1"
      else:
        a += "[0, 1)"
  else:
    a += b
c = 0
while c < len(a):
  if a[c] == "!":
    if a[c-1] in "0123456789":
      d = a[c-1]
      e = 2
      while c-e >= 0 and a[c-e] in "0123456789":
        d = a[c-e] + d
        e += 1
      e -= 1
      if "[" in a[c-e:c-1]:
        a = a[:c-e] + "{(" + a[c-e:]
        c += 2
        a = a[:c] + ").real}" + a[c+1:]
        c += 6
      else:
        a = a[:c-e] + "{(" + a[c-e:]
        c += 2
        a = a[:c] + ")}" + a[c+1:]
        c += 1
    else:
      f = 1
      d = a[c-1]
      e = 2
      while c-e >= 0 and f > 0:
        d = a[c-e] + d
        if a[c-e] in ")]}":
          f += 1
        elif a[c-e] in "([{":
          f -= 1
        e += 1
      e -= 1
      if "[" in a[c-e:c-1]:
        a = a[:c-e] + "{(" + a[c-e:]
        c += 2
        a = a[:c] + ").real}" + a[c+1:]
        c += 6
      else:
        a = a[:c-e] + "{(" + a[c-e:]
        c += 2
        a = a[:c] + ")}" + a[c+1:]
        c += 1
  c += 1
a = a.replace("{", "math.factorial(")
a = a.replace("}", ")")
if "[" in a:
    print(int(eval("(" + a.replace("[", "complex(") + ").real")) + 1)
else:
    print(int(eval(a)) + 1)
