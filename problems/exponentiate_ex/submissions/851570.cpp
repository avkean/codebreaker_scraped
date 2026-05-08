#include <bits/stdc++.h>
#define int unsigned long long
using namespace std;

int modmul(int a, int b, int m) {
    return (__uint128_t)a * b % m;
}

int modpow(int a, int b, int m) {
    int res = 1 % m;
    a %= m;

    while (b) {
        if (b & 1) res = modmul(res, a, m);
        a = modmul(a, a, m);
        b >>= 1;
    }

    return res;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int T; cin >> T;

    while (T--) {
        int A, B, M;
        cin >> A >> B >> M;
        cout << modpow(A, B, M) << "\n";
    }
}