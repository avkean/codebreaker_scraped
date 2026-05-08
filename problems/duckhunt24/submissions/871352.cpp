#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	
	ll n, b;
	cin >> n >> b;
	
	ll a[n+1], p[n+1]; p[0] = 0;
	for (ll i = 1; i <= n; ++i){
		cin >> a[i];
		p[i] = p[i-1] + a[i];
	}
	
	for (ll i = 0; i < b; ++i){
		ll x; cin >> x; cout << p[x] << "\n";
	}
}