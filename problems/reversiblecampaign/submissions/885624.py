n = int(input())
for i in range(n):
	a, b = map(int, input().split())
	if (b > a):
		print('Ram')
	else:
		print('Rem')