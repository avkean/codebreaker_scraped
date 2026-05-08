#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long N;
    int C;
    cin >> N >> C;

    if (N <= C) {
        long long ans = 1, base = 2;
        while (N) {
            if (N & 1) ans = ans * base % MOD;
            base = base * base % MOD;
            N >>= 1;
        }
        cout << ans << "\n";
        return 0;
    }

    int K = C + 1;

    vector<long long> coef(K, 1);
    vector<long long> pol(K), e(K);
    pol[0] = 1;
    if (K > 1) e[1] = 1;
    else e[0] = 1;

    auto combine = [&](vector<long long> a, vector<long long> b) {
        vector<long long> res(2 * K);
        for (int i = 0; i < K; i++)
            for (int j = 0; j < K; j++)
                res[i + j] = (res[i + j] + a[i] * b[j]) % MOD;

        for (int i = 2 * K - 1; i >= K; i--) {
            if (res[i] == 0) continue;
            for (int j = 1; j <= K; j++)
                res[i - j] = (res[i - j] + res[i] * coef[j - 1]) % MOD;
        }

        res.resize(K);
        return res;
    };

    long long exp = N;

    while (exp) {
        if (exp & 1) pol = combine(pol, e);
        e = combine(e, e);
        exp >>= 1;
    }

    vector<long long> init(K);
    long long val = 1;
    for (int i = 0; i <= C; i++) {
        if (i == 0) val = 1;
        else val = val * 2 % MOD;
        init[i] = val;
    }

    long long ans = 0;
    for (int i = 0; i < K; i++)
        ans = (ans + pol[i] * init[i]) % MOD;

    cout << ans << "\n";
    return 0;
}
