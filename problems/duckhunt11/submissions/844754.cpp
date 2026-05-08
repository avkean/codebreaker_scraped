#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
	
	
    ll n, q, k; 
    cin >> n >> q >> k;

    vector<ll> h(n);
    for (int i = 0; i < n; ++i) {
        cin >> h[i];
    }

    vector<ll> duckies(n + 1);
    duckies[1] = 0;
    for (int i = 2; i <= n; ++i) {
        duckies[i] = duckies[i / 2] + 1;
    }

    int mex = duckies[n] + 1;

    vector<vector<ll>> st(n, vector<ll>(mex));

    for (int i = 0; i < n; ++i) {
        st[i][0] = h[i];
    }

    for (int j = 1; j < mex; ++j) {
        for (int i = 0; i + (1 << j) <= n; ++i) {
            st[i][j] = max(st[i][j - 1], st[i + (1 << (j - 1))][j - 1]);
        }
    }

    while(q--) {
        ll L, R; 
        cin >> L >> R;
        L--; R--;  

        ll length = R - L + 1;

        ll j = duckies[length];

        ll ans = max(st[L][j], st[R - (1 << j) + 1][j]);
        cout << ans << "\n";
    }
    
    return 0;
}
