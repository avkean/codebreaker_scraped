def solve():
    # Read input
    N = int(input().strip())
    
    # Denominations in cents (from largest to smallest)
    denominations = [
        1000000,  # $10000
        500000,   # $5000
        100000,   # $1000
        50000,    # $500
        10000,    # $100
        5000,     # $50
        1000,     # $10
        500,      # $5
        100,      # $1
        50,       # 50c
        10,       # 10c
        5,        # 5c
        1         # 1c
    ]
    
    count = 0
    remaining = N
    
    # Greedy approach - take as many of the largest coin as possible
    for coin in denominations:
        if remaining >= coin:
            num_coins = remaining // coin
            count += num_coins
            remaining -= num_coins * coin
        
        # Early exit if we've reached exact amount
        if remaining == 0:
            break
    
    print(count)

if __name__ == "__main__":
    solve()