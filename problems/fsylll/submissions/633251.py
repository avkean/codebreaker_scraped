m = (10 ** 9) + 7
def mult(a, b):
	c = [[0] * 3 for _ in range(3)]
	for i in range(3):
		for j in range(3):
			for k in range(3):
				c[i][k] = (c[i][k] + a[i][j] * b[j][k]) % m
	return c
def exp(a, n):
	if(n == 0):
		return [[1,0,0],[0,1,0],[0,0,1]]
	return mult(exp(mult(a,a),n//2),a if n&1 else [[1,0,0],[0,1,0],[0,0,1]])
n = int(input())
a = [[2,0,1],[1,0,0],[0,1,0]]
a = exp(a, n)
print((2*a[2][0]+a[2][1]+a[2][2])%m)