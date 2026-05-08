import sys
input = sys.stdin.readline

def main():
    n, m = map(int, input().split())
    A = list(map(int, input().split()))
    B = set(map(int, input().split()))
    
    result = []
    
    # Traverse A in reverse
    for x in reversed(A):
        if x in B:
            result.append(x)
    
    print(*result)

if __name__ == "__main__":
    main()