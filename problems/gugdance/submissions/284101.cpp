#include <bits/stdc++.h>

using namespace std;
typedef long long int ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef long double ld;
#define mp make_pair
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
ll mod = 998244353;
ll inf = 2e18;
const ll maxn = 5e5 + 5;
const ll lg = 20;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
//inline ll gen_random(ll l, ll r) {
//    return uniform_int_distribution<ll>(l, r)(rng);
//}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n; cin >> n;
	vi p(n);
	rep(i,0,n) cin >> p[i];
	
	vector<vi> v;
	vector<int> s;
	vi used(n, 0);
	rep(i,0,n){
		if(!used[i]){
			used[i] = 1;
			vi u;
			u.pb(i);
			int x = p[i];
			while(x != i){
				used[x] = 1;
				u.pb(x);
				x = p[x];
			}
			v.pb(u);
			s.pb(sz(u));
		}
	}
	
	vi ord(sz(s));
	iota(all(ord), 0);
	sort(all(ord), [&](int i, int j){
		return sz(v[i]) < sz(v[j]);
	});
	
	vi ans(n);
	for(int i = 0; i < sz(s); ){
		int j = ord[i];
		int x = sz(v[j]);
		if(x % 2){
			int h = x/2 + 1;
			rep(k, 0, x){
				ans[v[j][k]] = v[j][(k + h) % x];
			}
			i++;
		}else{
			rep(k, 0, x){
				ans[v[j][k]] = v[ord[i + 1]][k];
				ans[v[ord[i + 1]][k]] = v[j][(k + 1) % x];	
			}
			i += 2;
		}
	}
	
	rep(i,0,n){
		cout << ans[i] << ' ';
	}
	
}

/*

9

*/