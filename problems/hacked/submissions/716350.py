x = int(input())

ans = []
if (x%2 == 0):
	x += 1
	ans.append(-1)
#2x+1=(x+1)^2-x^2
#-2x-1 = x^2-(x+1)^2

if (x > 0):
	a = (x-1)//2
	ans.append(-a);
	ans.append(a+1);
elif (x < 0):
	a = -(x+1)//2
	ans.append(a);
	ans.append(-a-1);
if (x == 3):
	ans.pop()
	ans.pop()
	ans.append(-2)
	ans.append(-3)
	ans.append(4)
if (x == -1):
	ans.pop();
	ans.pop();
	x += 100
	ans.append(-10)
	a = (x-1)//2
	ans.append(-a);
	ans.append(a+1);
print(len(ans))
for i in ans: print(i, end = ' ')