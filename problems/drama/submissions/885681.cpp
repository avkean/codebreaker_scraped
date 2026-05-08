#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
	ll n, q;
	cin >> n >> q;
	
	ll a[n];
	for (ll i = 0; i < n; ++i) cin >> a[i];
	sort(a, a+n);
	
	while (q--){
		ll s;
		cin >> s;
		ll cnt = lower_bound(a, a+n, s) - a;
		cout << cnt << "\n";
	}
}