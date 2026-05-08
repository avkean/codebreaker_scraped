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
// ll mod = 1e9 + 7;
ll mod = 998244353;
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

	int n, m;
	cin >> n >> m;

	vector<int> h(n);
	rep(i, 0, n) cin >> h[i];

	auto check = [&](int d) {
		vector<int> a(n);
		rep(i, 0, n) {
			a[i] = (h[i] <= d ? 0 : 1);
		}

		vector<int> p(n + 1);
		rep(i, 1, n + 1) {
			p[i] = p[i - 1] + a[i - 1];
		}
		rep(i, m, n + 1) {
			if (p[i] - p[i - m] == m) {
				return true;
			}
		}
		return false;
	};

	int lo = 0, hi = 1e9 + 1;
	while (hi - lo > 1) {
		int mid = (hi + lo) / 2;
		if (check(mid)) {
			lo = mid;
		} else {
			hi = mid;
		}
	}
	cout << lo;
}
/*


*/