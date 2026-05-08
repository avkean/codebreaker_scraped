n, m = input().split()
n, m = int(n), int(m)
n %= m
ans = 0
while(m and n):
	ans += ((m - 1) // n) * n
	m %= n
	if(m):
		n %= m
print(ans)