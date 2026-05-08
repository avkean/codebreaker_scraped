#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>

using namespace std;

// Helper function to check if a number is prime
bool is_prime(int n) {
    if (n <= 1) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (int i = 3; i * i <= n; i += 2) {
        if (n % i == 0) return false;
    }
    return true;
}

// Generate primes up to a limit using Sieve of Eratosthenes
vector <bool> sieve(int limit) {
    vector <bool> prime(limit + 1, true);
    prime[0] = prime[1] = false;
    for (int i = 2; i * i <= limit; ++i) {
        if (prime[i]) {
            for (int j = i * i; j <= limit; j += i) {
                prime[j] = false;
            }
        }
    }
    return prime;
}

// Function to check if the number contains a prime subsequence
bool has_prime_subsequence(int num, const vector <bool>& prime) {
    string str_num = to_string(num);
    int len = str_num.size();
    
    // Generate all possible subsequences and check if they are prime
    for (int mask = 1; mask < (1 << len); ++mask) {
        int subseq = 0;
        for (int i = 0; i < len; ++i) {
            if (mask & (1 << i)) {
                subseq = subseq * 10 + (str_num[i] - '0');
            }
        }
        // Check if subsequence is a prime
        if (subseq > 1 && prime[subseq]) {
            return true;
        }
    }
    return false;
}

int main() {
    int N;
    cin >> N;

    // Find all primes up to N using sieve
    vector <bool> prime = sieve(N);

    // Loop through all numbers from 1 to N
    for (int i = 1; i <= N; ++i) {
        if (has_prime_subsequence(i, prime)) {
            cout << "Up" << "\n";
        }
		
		else {
            cout << i << "\n";
        }
    }

    return 0;
}
