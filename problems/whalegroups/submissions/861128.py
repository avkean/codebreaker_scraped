q = input()
w = []
for i in range(len(q)):
	a = int(q[len(q)-1-i])*(10**i)
	if a:
		w.insert(0,str(a))
	
print(len(w))
print(" ".join(w))
	