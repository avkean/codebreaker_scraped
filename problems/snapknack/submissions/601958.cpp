#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define f first
#define s second
#define ii pair<ll, ll>
#define iii tuple<ll, ll, ll>
#define eb emplace_back

const ll maxn = 4064;
ll dp_inc[maxn], dp_dec[maxn];

void solve() {
	
	ll n;
	cin >> n;
	
	ll arr[n];
	for (ll i=0; i<n; i++) cin >> arr[i];
	
	dp_inc[0] = 1;
	for (ll i=1; i<n; i++) {
		dp_inc[i] = 1;
		for (ll j=0; j<i; j++) {
			if(arr[j] < arr[i]) dp_inc[i] = max(dp_inc[i], dp_inc[j]+1);
		}
	}
	
	dp_dec[0] = 1;
	for (ll i=1; i<n; i++) {
		dp_dec[i] = 1;
		for (ll j=0; j<i; j++) {
			if(arr[j] > arr[i]) dp_dec[i] = max(dp_dec[i], dp_dec[j]+1);
		}
	}
	
	//~ for (ll i=0; i<n; i++) cout << dp_inc[i] << " ";
	//~ cout << '\n';
	//~ for (ll i=0; i<n; i++) cout << dp_dec[i] << " ";
	
	ll ans = 0;
	
	// check if turning point is fixed
	for (ll i=0; i<n; i++) {
		ans = max(ans, dp_inc[i] + dp_dec[i] - 1);
	}
	
	// check otherwise
	for (ll i=1; i<n; i++) {
		for (ll j=0; j<i; j++) {
			if (arr[i] > arr[j]) ans = max(ans, dp_inc[j] + dp_dec[i]);
		}
	}
	
	cout << ans;
	
	
	return;
}

int main() {
	
    ios_base::sync_with_stdio(0);
    cin.tie(0);
	
	solve();
    
    return 0;
}
