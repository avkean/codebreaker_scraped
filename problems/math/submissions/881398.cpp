#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 1000000;

vector<bool> isPrime;

void sieve() {
    isPrime.assign(MAXN + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i * i <= MAXN; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j <= MAXN; j += i) {
                isPrime[j] = false;
            }
        }
    }
}

bool hasPrimeSubsequence(int x) {
    vector<int> digits;
    while (x > 0) {
        digits.push_back(x % 10);
        x /= 10;
    }
    reverse(digits.begin(), digits.end());

    int n = digits.size();
    int total = 1 << n;

    for (int mask = 1; mask < total; mask++) {
        long long val = 0;
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                val = val * 10 + digits[i];
            }
        }
        if (val <= MAXN && isPrime[val]) {
            return true;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    sieve();

    int N;
    cin >> N;

    for (int i = 1; i <= N; i++) {
        if (hasPrimeSubsequence(i)) {
            cout << "Up\n";
        } else {
            cout << i << "\n";
        }
    }

    return 0;
}