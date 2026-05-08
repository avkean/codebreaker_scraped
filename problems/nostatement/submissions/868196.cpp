#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tc;
    cin >> tc;

    vector<pair<ll,ll>> q(tc);
    ll max_n = 0;

    for (int i = 0; i < tc; i++) {
        cin >> q[i].first >> q[i].second;
        max_n = max(max_n, q[i].first);
    }

    vector<bool> is_prime(max_n + 1, true);
    is_prime[0] = is_prime[1] = false;

    for (ll i = 2; i * i <= max_n; i++) {
        if (is_prime[i]) {
            for (ll j = i * i; j <= max_n; j += i) {
                is_prime[j] = false;
            }
        }
    }
    vector<ll> primes;
    for (ll i = 2; i <= max_n; i++) {
        if (is_prime[i]) primes.push_back(i);
    }
    for (auto [n, m] : q) {
        auto it = upper_bound(primes.begin(), primes.end(), n);
        ll cnt = it - primes.begin();

        if (cnt < m) {
            cout << -1 << '\n';
        } else {
            cout << primes[cnt - m] << '\n';
        }
    }

    return 0;
}