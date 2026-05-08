N, S = input().split()
N = int (N)
if N == 1:
	print ("one")
elif N == 9:
	print (N)
elif S == "hello":
	print ("world")
elif S == "world" and N == 3:
	print ("andss")
elif S == "hmm" or N == 20:
	print ("sus")
elif len (S) > 5:
	print ("long")
elif len (S) == N:
	print ("equal")
elif N % 2 == 0:
	print ("2" * 21)
else:
	print ("clown")