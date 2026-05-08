previous_num = 0
current_num = 1
old_current_num = 0
n = int(input())
for i in range(n):
	old_current_num = current_num
	current_num = (current_num+previous_num)%(1000000000+7)
	previous_num = old_current_num
print(current_num)