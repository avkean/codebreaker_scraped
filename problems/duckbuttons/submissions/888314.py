#i remembered i might get banned for submitting too many chatgpt sols so heres my sol and ill stop aft this
#i forgot they all start on one
n,d = map(int, input().split())
buttons = list(map(int, input().split()))
buttons = buttons[1:]
buttons = buttons[::-1]
total = 0
largest = 0
for i in range(n-1): #and i suck
	largest = max(largest, buttons[i])
	total += largest
print(total)