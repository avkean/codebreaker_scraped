#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
    
    ll n, h0; cin >> n >> h0;
    vector<ll> a(n); for (auto& x : a) cin >> x;
    sort(a.begin(), a.end());
    cout << max(a.back(), h0) - min(a.front(), h0) << ' ';

    auto f = [&](bool b) {
		ll ans = 0, prev = h0;
		ll l = 0, r = n - 1;
		bool e = b;
		while (l <= r) {
			ll i = e ? r-- : l++;
			ll x1 = abs(prev - a[i]), x2 = abs(h0 - a[i]);
			ans += max(x1, x2);
			prev = a[i];
			e = !e;
		}
		return ans;
	};
	cout << max(f(0), f(1));
}
