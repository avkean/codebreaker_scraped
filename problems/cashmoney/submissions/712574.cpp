#include <iostream>
using namespace std;

const long long MOD = 1e9 + 12;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    long long N;
    cin >> N;

    long long sum1 = 0;    // Sum of Ai
    long long sum2 = 0;    // Sum of Ai^2

    for (long long i = 0; i < N; ++i) {
        long long x;
        cin >> x;
        sum1 = (sum1 + x) % MOD;
        sum2 = (sum2 + (x * x) % MOD) % MOD;
    }

    long long H = (2 * N % MOD * sum2 % MOD) % MOD;
    H = (H + 2 * sum1 % MOD * sum1 % MOD) % MOD;

    long long D = (sum2 * sum2) % MOD;

    long long HLD = (H - D + MOD) % MOD;

    cout << HLD << endl;

    return 0;
}