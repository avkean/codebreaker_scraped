import sys

def main():
    input = sys.stdin.read
    data = input().split()
    
    n = int(data[0])
    arr = list(map(int, data[1:n+1]))
    
    arr.sort()
    
    print(*arr)

if __name__ == "__main__":
    main()