n, k = [int(x)for x in input().split()]
print(" ".join([str((k%(2*(n-1)))%(n-2)),str(k//(2*(n-1))), str((k%(2*(n-1)))//(n-2))] + ['0']*(n-3)))