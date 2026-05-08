N = int(input())

N %= 1440

hours = N // 60
minutes = N % 60

print(f"{hours:02}{minutes:02}")