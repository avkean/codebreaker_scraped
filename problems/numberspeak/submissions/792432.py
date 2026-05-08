cap=["Zero","One","Two","Three","Four","Five","Six","Seven","Eight","Nine"]
low=["zero","one","two","three","four","five","six","seven","eight","nine"]

t=int(input())
for i in range(t):
	g=input()
	for k in range(len(g)):
		if k==0:
			print(cap[int(g[0])],end=" ")
		else:
			print(low[int(g[k])],end=" ")
	print()
