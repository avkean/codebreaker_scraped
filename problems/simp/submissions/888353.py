n = input()
aone, atwo = map(int,input().split())
bone, btwo = map(int,input().split())
cone, ctwo = map(int,input().split())
	
if (bone - aone) * (cone - aone) > 0 and (btwo - atwo) * (ctwo - atwo) > 0:
	print("YES")
else:
	print("NO")