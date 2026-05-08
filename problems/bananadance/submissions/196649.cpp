// ans.cpp 20 Mar 15, 19:57:26 100 0.874 Judging completed in 35.975s on FileMedia.
#include <cstdio>
#include <cmath>
#include <vector>
#include <map>
#include <bitset>
using namespace std;

map<int, int> factors;
int arr[5000005];
bitset<5000005> vis, notPrime;
vector<int> primes;

inline int readint() {
    int result = 0;
    char c = getchar_unlocked();
    while (!(c <= '9' && c >= '0')) c = getchar_unlocked();
    while (c <= '9' && c >= '0') {
        result = (result << 1) + (result << 3) + c - '0';
        c = getchar_unlocked();
    }
    return result;
}

long long modpow(long long base, long long exp, long long mod) {
    long long result = 1;
    for (base %= mod; exp; exp >>= 1) {
        if (exp & 1) result = (result * base) % mod;
        base = (base * base) % mod;
    }
    return result;
}

void update(int factor, int power = 1) {
    if (factors.count(factor))
        factors[factor] = max(factors[factor], power);
    else
        factors[factor] = power;
}

int getCycleLength(int loc) {
    int next = arr[loc], len = 1;
    while (next != loc) {
        ++len;
        vis[next] = true;
        next = arr[next];
    }
    return len;
}

void sieve(int size) {
    primes.push_back(2);
    for (int a = 3; a * a <= size; a += 2) {
        if (!notPrime[a]) {
            primes.push_back(a);
            for (int b = a * a; b <= size; b += a)
                notPrime[b] = true;
        }
    }
}

int main() {
    vector<int> numbers;
    int cows, mod;
    cows = readint(); mod = readint();
    sieve(cows);
    for (int a = 1; a <= cows; ++a) arr[a] = readint();
    for (int a = 1; a <= cows; ++a) {
        if (!vis[a]) {
            int len = getCycleLength(a);
            if (len != 1) numbers.push_back(len);
        }
    }
    for (int a = 0; a < numbers.size(); ++a) {
        int org = numbers[a];
        for (int b = 0; b < primes.size() && primes[b] * primes[b] <= org && numbers[a] > 1; ++b) {
            if (!(numbers[a] % primes[b])) {
                int times = 0;
                while (!(numbers[a] % primes[b])) {
                    ++times;
                    numbers[a] /= primes[b];
                }
                update(primes[b], times);
            }
        }
        if (numbers[a] > 1) update(numbers[a]);
    }
    long long lcm = 1;
    for (map<int, int>::iterator it = factors.begin(); it != factors.end(); ++it) {
        lcm *= modpow(it->first, it->second, mod);
        lcm %= mod;
    }
    printf("%lld\n", lcm);
    return 0;
}