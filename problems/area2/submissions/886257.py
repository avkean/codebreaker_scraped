n=int(input())
a=[int(input()) for _ in range(n)]
first=max(a)
a.remove(first)
print(max(a)*first)