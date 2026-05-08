#include <bits/stdc++.h>
using namespace std;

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
ll mod = 998244353;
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

    int n, m;
	cin >> n >> m;

	vector<ll> c1(n), b1(n), c2(m), b2(m);
	rep(i, 0, n) cin >> c1[i];
	rep(i, 0, n) cin >> b1[i];
	rep(i, 0, m) cin >> c2[i];
	rep(i, 0, m) cin >> b2[i];

	ld l = 0, r = 1e9;
	rep(it, 0, 100) {
		ld mid = (l + r) / 2;
		ld m1 = 1e18, m2 = 1e18;
		rep(i, 0, n) m1 = min(m1, (ld)c1[i] - mid * b1[i]);
		rep(i, 0, m) m2 = min(m2, (ld)c2[i] - mid * b2[i]);
		if (m1 + m2 <= 0) r = mid;
		else l = mid;
	}

	ld ans = r * 1e9;
	cout << (ll)ceill(ans - 1e-11);

}

/*

*/