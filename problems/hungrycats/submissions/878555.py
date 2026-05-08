n = int(input())
arr = list(map(int, input().split()))
issorted = False
arr2 = sorted(arr, reverse = True)
if arr == arr2:
  issorted = True
has_pos = any(x > 0 for x in arr)
has_neg = any(x < 0 for x in arr)

if issorted:
  print("Yes")
elif has_pos and has_neg:
    print("Yes")
else:
    print("No")