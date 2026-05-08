#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
	ll n;
	cin >> n;

	ll e1, e2;
	cin >> e1 >> e2;

	ll a1[n+1], a2[n+1];
	for (ll i = 1; i <= n; ++i) cin >> a1[i];
	for (ll i = 1; i <= n; ++i) cin >> a2[i];

	ll oneTwo[n], twoOne[n];
	for (ll i = 1; i < n; ++i) cin >> oneTwo[i];
	for (ll i = 1; i < n; ++i) cin >> twoOne[i];

	ll x1, y1;
	cin >> x1 >> y1;

	ll dp1[n+1], dp2[n+1];
	//dp1[i]: min no of minutes to end assembly until stage i at asm1
	//dp1[i]: min no of minutes to end assembly until stage i at asm2
	dp1[1] = e1 + a1[1];
	dp2[1] = e2 + a2[1];
	for (ll i = 2; i <= n; ++i){
		dp1[i] = min(dp1[i-1], dp2[i-1] + twoOne[i-1]) + a1[i];
		dp2[i] = min(dp2[i-1], dp1[i-1] + oneTwo[i-1]) + a2[i];
	}

	cout << min(dp1[n] + x1, dp2[n] + y1) << "\n";
}