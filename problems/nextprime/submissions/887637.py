target = int(input())

def isprime(n):
    if n < 2:
        return False
    for i in range(2, int(n ** 0.5) + 1):
        if n % i == 0:
            return False
    return True

def next_prime(n):
    while True:
        if isprime(n):
            return n
        n += 1

print(next_prime(target))