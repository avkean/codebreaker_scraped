#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll digit_sum(ll x) {
    ll s = 0;
    while (x) {
        s += x % 10;
        x /= 10;
    }
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<ll> a(n + 1);
    set<int> active;  

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        if (a[i] >= 10)
            active.insert(i);
    }

    while (q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int l, r;
            cin >> l >> r;

            auto it = active.lower_bound(l);

            while (it != active.end() && *it <= r) {
                int idx = *it;
                a[idx] = digit_sum(a[idx]);

                if (a[idx] < 10) {
                    it = active.erase(it);
                } else {
                    ++it;
                }
            }
        }
        else {
            int x;
            cin >> x;
            cout << a[x] << "\n";
        }
    }
}
