// ans.cpp 23 Mar 20, 02:50:39 100 0.02 Judging completed in 5.917s on AWS Oregon.
#include <iostream>
using namespace std;

int N;
const long long MOD = 1e9 + 7;
long long FACT[1000010] = {1, 1};
long long APSP[1000010] = {0, 1};

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> N;
    --N;
    for (long long a = 2; a <= N; ++a) {
        (FACT[a] = FACT[a - 1] * a) %= MOD;
        (APSP[a] = (a + 2) * APSP[a - 1] + ((a * a) % MOD) * FACT[a - 1]) %= MOD;
    }
    cout << APSP[N] << '\n';
    return 0;
}