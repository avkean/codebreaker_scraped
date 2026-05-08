n = int(input())
dp = [0] * (n + 1)
dp[0] = 1
dp[1] = n
s = n
MOD = 10 ** 9 + 7
for i in range(2,n+1):
	dp[i] = (s - dp[i-2] + (n - i + 2) + (n - 1) * (n - 1) + MOD) % MOD
	s = (s + dp[i]) % MOD
print(dp[n])