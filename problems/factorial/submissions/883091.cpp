#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;
const int MAXN = 100000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    cin >> Q;

    vector<int> queries(Q);
    int mx = 0;

    for (int i = 0; i < Q; i++) {
        cin >> queries[i];
        mx = max(mx, queries[i]);
    }

    vector<long long> fact(mx + 1);
    fact[0] = 1;

    for (int i = 1; i <= mx; i++) {
        fact[i] = (fact[i - 1] * i) % MOD;
    }

    for (int i = 0; i < Q; i++) {
        cout << fact[queries[i]] << "\n";
    }

    return 0;
}