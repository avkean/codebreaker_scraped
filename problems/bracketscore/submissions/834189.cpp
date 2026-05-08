#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	ll n;
	cin >> n;
	vector<ll> a(n), b(n);
	for (auto& x : a) cin >> x;
	for (auto& x : b) cin >> x;

	ll ans = 0;
	vector<ll> diff(n);
	for (ll i = 0; i < n; i++) {
		if ((i & 1) == 0) {
			ans += a[i];
			diff[i] = b[i] - a[i];
		} else {
			ans += b[i];
			diff[i] = a[i] - b[i];
		}
	}

	const ll m = n / 2;
	nth_element(diff.begin(), diff.begin() + m, diff.end(), greater<ll>());
	for (ll i = 0; i < m; i++) ans += diff[i];

	cout << ans;
}
