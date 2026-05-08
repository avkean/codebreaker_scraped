#include <iostream>
#include <vector>

using namespace std;

int main() {
    int K;
    if (!(cin >> K)) return 0;

    // The number of '1's follows the Fibonacci sequence: 1, 1, 2, 3, 5, 8...
    // We need the (K+1)-th Fibonacci number.
    long long mod = 1e9 + 7;
    long long a = 0; // F(0)
    long long b = 1; // F(1)

    for (int i = 0; i < K; ++i) {
        long long next = (a + b) % mod;
        a = b;
        b = next;
    }

    cout << b << endl;

    return 0;
}
