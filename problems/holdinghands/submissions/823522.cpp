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
	int n;
	cin>>n;
	vi c(n);
	REP(i, n) {
		cin>>c[i];
	}
	vll arr[2];
	ll d;
	REP(i, n) {
		cin>>d;
		arr[c[i]].pushb(d);
	}
	sort(all(arr[0]), greater<ll>());
	sort(all(arr[1]), greater<ll>());
	ll ans = 0, cur = 0;
	if(c[0] == 0) {
		arr[0].popb();
		int p = arr[0].size(), q = arr[1].size();
		REP(i, p) {
			cur += arr[0][i];
		}
		REP(i, q) {
			cur -= arr[1][i];
		}
		// cerr<<ans<<' ';
		ll w = arr[1][0];
		cur += w * p;
		ans = cur;
		arr[1].erase(arr[1].begin());
		q--;
		// cerr<<cur<<' ';
		int l = min(p, q);
		REP(i, l) {
			ll x = arr[0][i], y = arr[1][i];
			// cerr<<x<<' '<<y<<endl;
			cur += (p - i - 1) * (x + y) - w - x;
			w += x + y;
			// cerr<<cur<<' ';
			chmax(ans, cur);
		}
		cout << ans;
	}
	else {
		arr[1].popb();
		if(arr[1].empty()) {
			cout<<accumulate(all(arr[0]), 0ll);
			return 0;
		}
		int p = arr[0].size(), q = arr[1].size();
		REP(i, p) {
			cur += arr[0][i];
		}
		REP(i, q) {
			cur -= arr[1][i];
		}
		int m = p - 1 - q;
		ll w = arr[1][0];
		cur += w * (p-1);
		arr[1].erase(arr[1].begin());
		q--;
		// cerr<<cur<<' ';
		int l = min(p-1, q);
		// cerr<<m;
		ans = cur + (m > 0 ? arr[0][0] : arr[0].back()) * m;
		// cerr<<ans<<' ';
		REP(i, l) {
			ll x = arr[0][i], y = arr[1][i];
			// cerr<<x<<' '<<y<<endl;
			cur += (p - i - 2) * (x + y) - w - x;
			w += x + y;
			// cerr<<cur<<' ';
			chmax(ans, cur + (m > 0 ? arr[0][i+1] : arr[0].back()) * m);
		}
		cout << ans;
	}
	
}