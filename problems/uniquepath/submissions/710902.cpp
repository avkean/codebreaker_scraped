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

struct DSU {
    vector<int> f, siz;
    
    DSU() {}
    DSU(int n) {
        init(n);
    }
    
    void init(int n) {
        f.resize(n);
        iota(f.begin(), f.end(), 0);
        siz.assign(n, 1);
    }
    
    int find(int x) {
        while (x != f[x]) {
            x = f[x] = f[f[x]];
        }
        return x;
    }
    
    bool same(int x, int y) {
        return find(x) == find(y);
    }
    
    bool merge(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) {
            return false;
        }
        siz[x] += siz[y];
        f[y] = x;
        return true;
    }
    
    int size(int x) {
        return siz[find(x)];
    }
};



int main() {
    ios::sync_with_stdio(0);
	cin.tie(0);
	
	ll n, m, q;
	cin >> n >> m >> q;
	
	vector<pll> e0, e1;
	rep(i, 0, q){
		int a, b, c;
		cin >> a >> b >> c;
		if(c == 0){
			e0.push_back({a, b});
		}else{
			e1.push_back({a, b});
		}
	}
	
	if (m == n - 1){
		if (e1.empty()) {
			cout << "Yes";
			return 0;
		} else {
			cout << "No";
			return 0;
		}
	}
	
	DSU dsu0(n);
	for (auto [a, b]: e0) {
		dsu0.merge(a, b);
	}
	for(auto [a, b]: e1){
		if(dsu0.same(a, b)){
			cout << "No";
			return 0;
		}
	}
	
	ll k = 0;
	rep(i, 0, n){
		if (dsu0.find(i) == i) {
			k++;
		}
	}

	ll maximum_edges = n + k * (k - 3) / 2;

	if (m > maximum_edges) {
		cout << "No";
		return 0;
	}
	
	cout << "Yes";
	
	
	
}

/*



*/