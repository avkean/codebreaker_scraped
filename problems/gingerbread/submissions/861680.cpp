#include <bits/stdc++.h>
using namespace std;

template<typename T>
ostream& operator<<(ostream& os, const vector<T>& v) {
    os << "[";
    for (int i = 0; i < v.size(); ++i) os << v[i] << (i == v.size() - 1 ? "" : ", ");
    return os << "]";
}
void dbg_out() { cerr << endl; }
template<typename Head, typename... Tail>
void dbg_out(Head H, Tail... T) { cerr << ' ' << H; dbg_out(T...); }
#define dbg(...) cerr << "(" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)

typedef long long int ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef long double ld;
//#define mp make_pair
#define pb push_back
#define eb emplace_back
#define ti tuple<ll,ll,ll>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define nl '\n'
#define cma <<','<<
ll mod = 1e9 + 7;
ll inf = 1e18;
const int maxn = 1e5+5;
const ll lg = 20;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
// inline ld gen_random(ld l, ld r) {
//     return uniform_real_distribution<ld>(l, r)(rng);
// }

int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

	int n;
	cin >> n;

	vector<int> a(n);
	rep(i, 0, n) {
		cin >> a[i];
	}

	auto ok = [&](const vector<int>& v) {
		int r = v[0];
		rep(i, 1, n) {
			r = __gcd(r, v[i]);
			if (r == 1) return true;
		}
		return (r == 1);
	};

	if (ok(a)) {
		cout << 0 << nl;
		return 0;
	}
	if (n >= 9) {
		cout << 1;
		return 0;
	}

	auto dfs = [&](auto self, int i, int r, vector<int>& v) -> bool{
		if (i == n) return (r == 0) && ok(v);
		if (r == 0) return ok(v);

		rep(x, 0, r + 1) {
			v[i] += x;
			if (self(self, i + 1, r - x, v)) return true;
			v[i] -= x;
		}
		return false;
	};

	rep(s, 1, 10) {
		vector<int> b = a;
		if (dfs(dfs, 0, s, b)) {
			cout << s << nl;
			return 0;
		}
	}

}
/*


*/