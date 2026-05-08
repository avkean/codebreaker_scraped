import math

n = int(input())
text = input()
a,b = map(int,input().split())
print(text * ((a+math.ceil(b/n))*2+1))