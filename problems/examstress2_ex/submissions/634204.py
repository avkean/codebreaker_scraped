def main():
    data=open(0).read().split()
    n,k=int(data[0]),int(data[1])
    if n != 0:
        v = [int(_) for ind,_ in enumerate(data) if ind>=2]
        v.sort()
        total = 0
        count = 0
        change = True
        for i in range(n):
            total += v[i] - k - 0.5
            if total >= 0:
                total -= v[i] - (k+0.5)*(i+1)
                change = False
                break
            count += 1
        if change:
            total += (k+0.5)*n
        print(n - count, round(total))
    else:
        print(0,0)

main()