#include <bits/stdc++.h>

using namespace std;
typedef long long int ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef long double ld;
//#define mp make_pair
#define pb push_back
#define eb emplace_back
#define ti tuple<ll,ll,ll>
#define vi vector<int>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define repd(i,a,b) for(ll i=(a)-1; i!=(b)-1; i--)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define me(a, x) memset(a, x, sizeof(a))
#define nl '\n'
#define cma <<','<<
//ll mod = 998244353;
ll inf = 1e18;
const int maxn = 1e6+5;
const ll lg = 20;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
inline ld gen_random(ld l, ld r) {
    return uniform_real_distribution<ld>(l, r)(rng);
}


int main() {
    ios::sync_with_stdio(0);
	cin.tie(0);
	
	int n; cin >> n;
	vector<ll> d(n), h(n), w(n);
	
	rep(i, 0, n){
		cin >> d[i] >> h[i] >> w[i];
	}
	ll l, r; 
	cin >> l >> r;
	
	ll lo = 0, hi = h[0];
	vector<pll> v;
	v.emplace_back(0, 0);
	v.emplace_back(l, w[0]);
	
	rep(i, 1, n) {
		ll diff = d[i] - d[i - 1];
		if(diff > h[i - 1]){
			cout << -1;
			return 0;
		}
		
		lo += diff;
		ll next_hi = lo + h[i];
		while(!v.empty()){
			auto [last_pos, last_power] = v.back();
			if (next_hi < last_pos) {
				v.pop_back();
			} else {
				break;
			}
		}
		
		ll last_popped = min(hi, next_hi);
		while(!v.empty()){
			auto [last_pos, last_power] = v.back();
			if(w[i] <= last_power && lo <= last_pos){
				last_popped = last_pos;
				v.pop_back();
			} else {
				break;
			}
		}
		
		auto [last_pos, last_power] = v.back();
		if (w[i] > last_power) {
			v.emplace_back(last_popped, w[i]);
		} else {
			v.emplace_back(lo, w[i]);
		}

		hi = next_hi;
	}
	
	ll final_pos = lo + r;
	while(!v.empty()) {
		if(final_pos <= v.back().ff){
			v.pop_back();
		} else {
			break;
		}
	}
	
	ll ans = 0;
	rep(i, 1, v.size()){
		ll diff = v[i].ff - v[i - 1].ff;
		ans += diff * v[i - 1].ss;
	}
	ans += (final_pos - v.back().ff) * v.back().ss;
	
	cout << ans;
}

/*
2
0 8 3
2 5 2
5 5

3
0 8 1
2 4 1
5 8 1
7 8




*/