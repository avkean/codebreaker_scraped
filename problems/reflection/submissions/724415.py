def solve():
	t = int(input())
	ax, ay, bx, by, cx, cy = map(int,input().split())
	dx, dy, ex, ey, fx, fy = map(int,input().split())
	ax, ay, bx, by, cx, cy = ax - dx, ay - dy, bx - dx, by - dy, cx - dx, cy - dy
	ex, ey, fx, fy = ex - dx, ey - dy, fx - dx, fy - dy
	if((ax * fy - ay * fx) % (ex * fy - ey * fx)):
		print(-1)
		return
	if((ex * ay - ey * ax) % (ex * fy - ey * fx)):
		print(-1)
		return
	ax, ay = (ax * fy - ay * fx) // (ex * fy - ey * fx), (ex * ay - ey * ax) // (ex * fy - ey * fx)
	if((bx * fy - by * fx) % (ex * fy - ey * fx)):
		print(-1)
		return
	if((ex * by - ey * bx) % (ex * fy - ey * fx)):
		print(-1)
		return
	bx, by = (bx * fy - by * fx) // (ex * fy - ey * fx), (ex * by - ey * bx) // (ex * fy - ey * fx)
	if((cx * fy - cy * fx) % (ex * fy - ey * fx)):
		print(-1)
		return
	if((ex * cy - ey * cx) % (ex * fy - ey * fx)):
		print(-1)
		return
	cx, cy = (cx * fy - cy * fx) // (ex * fy - ey * fx), (ex * cy - ey * cx) // (ex * fy - ey * fx)
	if((ax & 1) or (ay & 1) or (not (bx & 1)) or (by & 1) or (cx & 1) or (not (cy & 1))):
		print(-1)
		return
	if(abs(ax * by + bx * cy + cx * ay - ay * bx - by * cx - cy * ax) != 1):
		print(-1)
		return
	op = []
	while(1):
		long = max(((bx - cx) ** 2 + (by - cy) ** 2, 0), ((ax - cx) ** 2 + (ay - cy) ** 2, 1), ((ax - bx) ** 2 + (ay - by) ** 2, 2))
		if(long[0] == 2):
			break
		if(long[1] == 0):
			op.append("BA")
			bx = 2 * ax - bx
			by = 2 * ay - by
		elif(long[1] == 1):
			op.append("AB")
			ax = 2 * bx - ax
			ay = 2 * by - ay
		else:
			op.append("AC")
			ax = 2 * cx - ax
			ay = 2 * cy - ay
	if(bx == ax - 1):
		op.append("BA")
	if(cy == ay - 1):
		op.append("CA")
	for i in range(ax//2):
		op.append("BA")
		op.append("AB")
		op.append("CB")
		op.append("CA")
	for i in range(-ax//2):
		op.append("CA")
		op.append("CB")
		op.append("AB")
		op.append("BA")
	for i in range(ay//2):
		op.append("CA")
		op.append("AC")
		op.append("BC")
		op.append("BA")
	for i in range(-ay//2):
		op.append("BA")
		op.append("BC")
		op.append("AC")
		op.append("CA")
	print(len(op))
	print("\n".join(op))
solve()