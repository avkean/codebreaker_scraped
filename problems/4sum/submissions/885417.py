def solve():
    inputs = []
    while True:
        try:
            inputs.extend(input().split())
        except EOFError:
            break
            
    if not inputs:
        return
        
    inputs = [int(x) for x in inputs]
    
    a = inputs[0]
    b = inputs[1]
    c = inputs[2]
    d = inputs[3]
    
    A = inputs[4 : 4 + a]
    B = inputs[4 + a : 4 + a + b]
    C = inputs[4 + a + b : 4 + a + b + c]
    D = inputs[4 + a + b + c : 4 + a + b + c + d]
    
    ab_sums = {}
    for x in A:
        for y in B:
            ab_sums[x + y] = (x, y)
            
    for z in C:
        for w in D:
            target = -(z + w)
            if target in ab_sums:
                x = ab_sums[target][0]
                y = ab_sums[target][1]
                print(x, y, z, w)
                return

if __name__ == "__main__":
    solve()