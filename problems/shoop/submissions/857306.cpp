#include <bits/stdc++.h>
using namespace std;

#define MOD1 1000000007
#define MOD2 998244353
#define fir first
#define sec second

#define pushf push_front
#define pushb push_back
#define popf pop_front
#define popb pop_back
#define mp make_pair
#define all(a) a.begin(), a.end()
#define lbound(v, x) lower_bound(all(v), x) - v.begin()
#define ubound(v, x) upper_bound(all(v), x) - v.begin()
#define chmax(a, b) a = max(a, b)
#define chmin(a, b) a = min(a, b)

#define FOR1(a) for (int _ = 0; _ < (a); ++_)
#define FOR2(i, a) for (int i = 0; i < (a); ++i)
#define FOR3(i, a, b) for (int i = (a); i < (b); ++i)
#define RFOR1(a) for (int _ = (a)-1; _ >= 0; --_)
#define RFOR2(i, a) for (int i = (a)-1; i >= 0; --i)
#define RFOR3(i, a, b) for (int i = (b)-1; i >= (a); --i)
#define overload3(a, b, c, d, ...) d
// Always choose the fourth argument to call. Hence, which function to call is determined by the number of given arguments.
#define REP(...) overload3(__VA_ARGS__, FOR3, FOR2, FOR1)(__VA_ARGS__)
#define RREP(...) overload3(__VA_ARGS__, RFOR3, RFOR2, RFOR1)(__VA_ARGS__)

typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;
typedef pair<ll, ll> pll;
typedef vector<ll> vll;
typedef vector<bool> vb;
typedef vector<char> vc;
typedef vector<string> vs;
typedef vector<pii> vpii;
typedef vector<pll> vpll;
typedef vector<vi> vvi;
typedef vector<vll> vvll;
typedef vector<vb> vvb;
typedef vector<vc> vvc;
typedef vector<vpii> vvpii;
typedef vector<vpll> vvpll;
typedef queue<int> qi;
typedef queue<ll> qll;
typedef queue<pii> qpii;
typedef queue<pll> qpll;
typedef deque<int> dqi;
typedef deque<ll> dqll;
typedef deque<pii> dqpii;
typedef deque<pll> dqpll;
typedef priority_queue<int> pqi;
typedef priority_queue<ll> pqll;
typedef priority_queue<pii> pqpii;
typedef priority_queue<pll> pqpll;
typedef priority_queue<int, vi, greater<int> > r_pqi;
typedef priority_queue<ll, vll, greater<ll> > r_pqll;
typedef priority_queue<pii, vpii, greater<pii> > r_pqpii;
typedef priority_queue<pll, vpll, greater<pll> > r_pqpll;

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n;
	ll k;
	cin>>n>>k;
	vll spec = {0ll}, norm = {0ll};
	REP(i, n) {
		int op;
		ll a;
		cin>>op>>a;
		if(op == 1) {
			spec.pushb(a);
		}
		else {
			norm.pushb(a);
		}
	}
	// cerr<<spec.size();
	sort(all(spec));
	sort(all(norm));
	int m = norm.size();
	vll pref(m);
	REP(i, 1, m) {
		pref[i] = norm[i] + pref[i-1];
	}
	int d = 0;
	auto calc = [&] (ll f, ll v) {
		while(d < m-1 && norm[d+1] <= f) d++;
		// cerr<<norm[d]<<endl;
		int lo = d, hi = m-1;
		while(lo < hi) {
			int mid = (lo + hi + 1) / 2;
			ll val = pref[mid] - pref[d] - (mid - d) * f;
			if(val <= v) {
				lo = mid;
			}
			else {
				hi = mid - 1;
			}
		}
		// cerr<<f<<' '<<v<<' '<<lo<<endl;
		return lo;
	};
	int ans = calc(0, k);
	REP(i, 1, spec.size()) {
		k -= max(spec[i] - (i-1), 0ll);
		// cerr<<k<<' ';
		if(k < 0) break;
		chmax(ans, i + calc(i, k));
	}
	cout<<ans<<endl;
}