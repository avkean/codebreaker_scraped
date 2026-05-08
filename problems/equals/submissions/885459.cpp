#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll parent[100001];
ll rnk[100001];

ll root(ll x){
	if(parent[x] == x) return x;
	return parent[x] = root(parent[x]);
}

void conn(ll x, ll y){
	ll rx = root(x), ry = root(y);
	if(rx == ry) return;
	if(rnk[rx] > rnk[ry]){
		parent[ry] = rx;
	}
	else if(rnk[rx] < rnk[ry]){
		parent[rx] = ry;
	}
	else{
		parent[ry] = rx;
		rnk[rx]++;
	}
}

bool isc(ll x, ll y){
	return root(x) == root(y);
}

int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	ll n, m;	cin >> n >> m;
	vector<ll> p(n+1);
	vector<ll> v(n+1);
	for(ll i = 1; i <= n; i++){
		cin >> p[i];
		v[p[i]] = i;
	}
	for(ll i = 1; i <= n; i++){
		rnk[i] = 1;
		parent[i] = i;
	}
	while(m--){
		ll x, y;	cin >> x >> y;
		conn(x, y);
	}
	ll ans = 0;
	for(int i = 1; i <= n; i++){
		ans += isc(i, v[i]);
	}
	cout << ans;
}
