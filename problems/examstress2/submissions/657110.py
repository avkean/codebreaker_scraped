def fuckyoueket():
  n,k = list(map(int, input().split()))
  if n==0:
    print("0 0")
    exit()
  w = list(map(int, input().split()))

  total = sum(w)
  w.sort(reverse=True)
  for i in range(n):
    if int(total/(n-i) + 0.5) <= k:
      print(i, total)
      exit()
    total -= w[i]

  print(n,0)

fuckyoueket()

"""
2 2
2 3
"""