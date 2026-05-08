#include <bits/stdc++.h>
#include <climits>

using namespace std;
#define ll long long

int32_t main() {
	ll N, Q;
	cin.tie(0); cout.tie(0); ios::sync_with_stdio(0);
	cin >> N >>Q;
	ll A[N];
	multiset<ll> L;
	for (ll i = 0; i < N; i++) {
	    cin >> A[i];
		L.insert(A[i]);
	}
    ll s = LLONG_MAX;
    ll ans = 0;
    for (ll i = 0; i < N; i++) {
        if (A[i] <= s) {
            s = A[i];
        }
	    ans += A[i];
    }
    ll removed = 0;
    cout << ans - s << '\n';
	for (ll i = 0; i < Q; i++) {
	    ll x, v;
		cin >> x >> v;
		x-=1;
		removed += A[x] - v;
	    L.erase(L.find(A[x]));
		L.insert(v);
		A[x] = v;
		s = *L.begin();

		cout << ans - removed - s << '\n';

	}
}
