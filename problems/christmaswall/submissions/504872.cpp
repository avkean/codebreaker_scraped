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
const int maxn = 4e5+5;
const ll lg = 20;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
inline ld gen_random(ld l, ld r) {
    return uniform_real_distribution<ld>(l, r)(rng);
}

typedef complex<double> C;
typedef vector<double> vd;
void fft(vector<C>& a) {
	int n = sz(a), L = 31 - __builtin_clz(n);
	static vector<complex<long double>> R(2, 1);
	static vector<C> rt(2, 1);  // (^ 10% faster if double)
	for (static int k = 2; k < n; k *= 2) {
		R.resize(n); rt.resize(n);
		auto x = polar(1.0L, acos(-1.0L) / k);
		rep(i,k,2*k) rt[i] = R[i] = i&1 ? R[i/2] * x : R[i/2];
	}
	vi rev(n);
	rep(i,0,n) rev[i] = (rev[i / 2] | (i & 1) << L) / 2;
	rep(i,0,n) if (i < rev[i]) swap(a[i], a[rev[i]]);
	for (int k = 1; k < n; k *= 2)
		for (int i = 0; i < n; i += 2 * k) rep(j,0,k) {
			// C z = rt[j+k] * a[i+j+k]; // (25% faster if hand-rolled)  /// include-line
			auto x = (double *)&rt[j+k], y = (double *)&a[i+j+k];        /// exclude-line
			C z(x[0]*y[0] - x[1]*y[1], x[0]*y[1] + x[1]*y[0]);           /// exclude-line
			a[i + j + k] = a[i + j] - z;
			a[i + j] += z;
		}
}
vd conv(const vd& a, const vd& b) {
	if (a.empty() || b.empty()) return {};
	vd res(sz(a) + sz(b) - 1);
	int L = 32 - __builtin_clz(sz(res)), n = 1 << L;
	vector<C> in(n), out(n);
	copy(all(a), begin(in));
	rep(i,0,sz(b)) in[i].imag(b[i]);
	fft(in);
	for (C& x : in) x *= x;
	rep(i,0,n) out[i] = in[-i & (n - 1)] - conj(in[i]);
	fft(out);
	rep(i,0,sz(res)) res[i] = imag(out[i]) / (4 * n);
	return res;
}

void print(auto v){
	for(auto i: v){
		cout << i << " ";
	}
	cout << nl;
}

const int K = 1800;

int main() {
    ios::sync_with_stdio(0);
	cin.tie(0);
	
	int n,m; cin >> n >> m;
	vd a(n), b(m);
	rep(i,0,n){
		cin >> a[i];
	}
	rep(i,0,m){
		cin >> b[i];
	}
	
	reverse(all(b));
	
	vector<vd> blocks;
	
	vd temp;
	rep(i,0,n){
		temp.pb(a[i]);
		if(temp.size() == K || i == n - 1){
			vd prod = conv(temp, b);
			blocks.pb(prod);
			temp.clear();
		}
	}
	
	int q; cin >> q;
	while(q--){
		int x,y,l; cin >> x >> y >> l;
		int xlast = x + l;
		y = m - 1 - y;
		
		ll ans = 0;
		while(x < xlast){
			if(x % K != 0 || x + K > xlast){
				ans += 1LL * a[x] * b[y];
				x++; 
				y--;
			}else{
				ans += round(blocks[x / K][y]);
				x += K;
				y -= K;
			}
		}
		cout << ans << nl;
	}
	
	
	
	
}

/*



*/