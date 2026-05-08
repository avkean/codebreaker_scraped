def solve():
    line1 = input()
    if not line1:
        return
    n = int(line1)
    s = input().strip()
    h = list(map(int, input().split()))
    
    max_k_doubled = 0
    current_type = s[0]

    if current_type == '<':
        current_stat = h[0]
    else:
        current_stat = h[0]

    for i in range(n - 1):
        char = s[i]
        
        if char != current_type:
            current_type = char
            if current_type == '<':
                current_stat = h[i] - i
            else:
                current_stat = h[i] + i
        
        if current_type == '<':
            val = h[i+1] - (i + 1)
            diff = current_stat - val
            if diff > max_k_doubled:
                max_k_doubled = diff
            if val > current_stat:
                current_stat = val
        else:
            val = h[i+1] + (i + 1)
            diff = val - current_stat
            if diff > max_k_doubled:
                max_k_doubled = diff
            if val < current_stat:
                current_stat = val

    print((max_k_doubled + 1) // 2)

if __name__ == '__main__':
    solve()