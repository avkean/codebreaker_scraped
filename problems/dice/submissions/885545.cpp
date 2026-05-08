#include <bits/stdc++.h>
using namespace std;

const int MAXN = 10000000;
const int MOD = 1000000007;

int spf[MAXN + 1];

void sieve() {
    for (int i = 1; i <= MAXN; i++) spf[i] = i;
    for (int i = 2; 1LL * i * i <= MAXN; i++) {
        if (spf[i] == i) {
            for (int j = i * i; j <= MAXN; j += i) {
                if (spf[j] == j) spf[j] = i;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    sieve();

    int Q;
    cin >> Q;

    while (Q--) {
        int m;
        cin >> m;

        long long div = 1;
        int x = m;

        while (x > 1) {
            int p = spf[x];
            int cnt = 0;
            while (x % p == 0) {
                x /= p;
                cnt++;
            }
            div *= (2LL * cnt + 1);
        }

        long long ans = (div + 1) / 2;
        cout << (ans % MOD) << '\n';
    }

    return 0;
}