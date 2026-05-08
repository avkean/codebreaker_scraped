#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MOD = 998244353;
#define ii pair<ll,ll>
#define fi first
#define se second
#define show(x) cerr << #x << " is " << x << endl;
ii findpos(ll m){
	if (m == 1){
		return {0,0};
	}
	ll l = sqrt(m);
	if(l%2==0) l--;
	ll x = -l/2; ll y = -l/2;
	ll cur = l*l;
	if (cur == m){
		//show(x);
		//show(y);
		return {x,y};
	}
	//y--;
	if (cur + 1 + l >= m){
		//show(x+(m-(cur+1)));
		//show(y-1);
		return {x+(m-(cur+1)) , y-1};
	}
	cur += l + 1;
	x += l;
	if (cur + 1 + l >= m){
		//show(x);
		//show(y+(m-(cur+1)));
		return {x, y+(m-(cur+1))};
	}
	cur += l+1;
	y += l;
	if (cur + 1 + l >= m){
		//show(x-(m-cur));
		//show(y);
		return {x-(m-cur) , y};
	}
	cur += l+1;
	x -= l+1;
	if (cur + 1 + l >= m){
		//show(x);
		//show(y-(m-(cur)));
		return {x, y-(m-(cur))};
	}
}


int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	ll n;
	cin >> n;
	map<char ,vector<ll>> mp;
	for (ll i = 0; i < n; i++){
		char c;
		cin >> c;
		mp[c].push_back(i+1);
	}
	ll p;
	cin >> p;
	while(p--){
		ll a, b;
		char c, d;
		cin >> a >> c >> b >> d;
		ll n1, n2;
		if (a%mp[c].size() != 0 && mp[c].size() != 1)
		n1 = n*((a-1)/mp[c].size())+mp[c][(a%mp[c].size())-1];
		else
		n1 = n*((a-1)/mp[c].size())+mp[c][mp[c].size()-1];
		if (b%mp[d].size() != 0 && mp[d].size() != 1)
		n2 = n*((b-1)/mp[d].size())+mp[d][(b%mp[d].size())-1];
		else
		n2 = n*((b-1)/mp[d].size())+mp[d][mp[d].size()-1];
		//cout << n1 << " " << n2 << endl;
		cout << abs(findpos(n1).fi-findpos(n2).fi) + abs(findpos(n1).se-findpos(n2).se) << endl;
	}
}

