#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
	ll n,m;
	cin >> n >> m;
	ll mushrooms[n];
	for(ll i=0;i<n;i++) {
		cin >> mushrooms[i];
	}
	for(ll i=0;i<m;i++) {
		ll cmd;
		cin >> cmd;
		if(cmd==0) {
			ll a,b;
			cin >> a >> b;
			ll maxi=LLONG_MIN;
			for(ll i=a;i<=b;i++) {
				maxi=max(maxi,mushrooms[i]);
			}
			cout << maxi << "\n";
		}
		else {
			ll x,y;
			cin >> x >> y;
			mushrooms[x]=y;
		}
	}
}
			
				