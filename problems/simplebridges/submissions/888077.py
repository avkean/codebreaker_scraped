N, K, S, E = map (int, input().split())
if S % K == E % K:
	print ("Yes")
else:
	print ("No")