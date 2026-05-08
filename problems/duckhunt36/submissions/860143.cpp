#include <bits/stdc++.h>
 
using namespace std;
typedef long long int ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef long double ld;
//#define mp make_pair
#define pb push_back
#define vi vector<ll>
#define vii vector<pair<ll,ll>>
#define ti tuple<ll,ll,ll>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define repd(i,a,b) for(ll i=(a)-1; i!=(b)-1; i--)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define me(a, x) memset(a, x, sizeof(a))
#define nl '\n'
#define cma <<','<<
ll mod = 1e9+7;
ll inf = 2e18;
const ll maxn = 1e6+5;
const ll lg = 20;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
//inline ll gen_random(ll l, ll r) {
//    return uniform_int_distribution<ll>(l, r)(rng);
//}
 
void compress(vector<ll>& v){
	priority_queue<int, vector<int>, greater<int>> pq;
	for(auto i: v){
		pq.push(i);
	}
	v.clear();
	while(!pq.empty()){
		int x = pq.top();
		pq.pop();
		if(sz(v) >= 2 && v[sz(v) - 2] == x){
			v.pop_back();
			pq.push(2 * x);
		}else{
			v.pb(x);
		}
	}
}
 
template<ll len = 1>
ll subsum(vector<ll>& v, ll s){
	if (s >= len) {
        return subsum<min(len*2, maxn)>(v, s);
    }
 
    bitset<len> f;
    f[0] = 1;
    for(auto i: v){
    	f |= (f << i);
	}
	
	ll res = 0;
	rep(i,0,s/2 + 1){
		if(f[i]){
			res = max(res, 1LL * i * (s - i));
		}
	}
    return res;
}
 
 
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
 
	int n; cin >> n;
	vector<vector<int>> g(n);
	vector<int> par(n);
	
	rep(i,1,n){
		int x; cin >> x;
		x--;
		par[i] = x;
		g[x].pb(i);
	}
	
	vector<ll> siz(n, 1);
	for(int i = n - 1; i >= 1; i--){
		siz[par[i]] += siz[i];
	}
	
	auto solve = [&](vector<ll>& v) -> ll{
		if(v.empty()) return 0;
		compress(v);
		
		ll s = accumulate(all(v), 0LL);
		
		if(v.back() >= s/2){
			return 1LL * v.back() * (s - v.back());
		}
		
		return subsum(v, s);
	};
	
	ll ans = 0;
	rep(i,0,n){
		vector<ll> v;
		for(auto x: g[i]){
			v.pb(siz[x]);
		}
		ans += solve(v);
	}
	
	cout << ans;
}	