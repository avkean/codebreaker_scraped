input()
ax, ay = map (int, input().split())
bx, by = map (int, input().split())
cx, cy = map (int, input().split())
if ((bx < ax) == (cx < ax)) and ((by < ay) == (cy < ay)):
	print ("YES")
else:
	print ("NO")