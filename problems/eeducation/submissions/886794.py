n,m=[int(e) for e in input().split()]
a=input().split()
b=set(input().split())
result=[e for e in a if e in b][::-1]
print(" ".join(result))