import sys
input = sys.stdin.readline

def can(x, arr, n):
    total = 0
    for a in arr:
        total += (a + x - 1) // x  # ceil(a / x)
        if total > n:
            return False
    return True

def main():
    n, m = map(int, input().split())
    arr = [int(input()) for _ in range(m)]
    
    left, right = 1, max(arr)
    answer = right
    
    while left <= right:
        mid = (left + right) // 2
        if can(mid, arr, n):
            answer = mid
            right = mid - 1
        else:
            left = mid + 1
    
    print(answer)

if __name__ == "__main__":
    main()