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
	cin>>n;
	vi adj(n);
	vll w(n);
	REP(i, n) {
		cin>>adj[i]>>w[i];
		adj[i]--;
	}
	
	vi vis(n, 0);
	vi stk;
	vb oncyc(n);
	vvi cyc;
	function<void(int)> dfs = [&](int u) {
		stk.pushb(u);
		vis[u] = 1;
		int v = adj[u];
		if(vis[v] == 0) {
			dfs(v);
		}
		else if(vis[v] == 1) {
			vi tmp;
			RREP(i, stk.size()) {
				tmp.pushb(stk[i]);
				oncyc[stk[i]] = 1;
				if(stk[i] == v) {
					break;
				}
			}
			reverse(all(tmp));
			cyc.pushb(tmp);
		}
		stk.popb();
		vis[u] = 2;
	};
	REP(i, n) {
		if(!vis[i]) dfs(i);
	}

	vvpii rev(n);
	REP(i, n) {
		if(!oncyc[i]) {
			rev[adj[i]].pushb(mp(i, w[i]));
		}
	}
	vb down;
	vi close;
	ll dm, ans;
	function<ll(int)> diam = [&](int u) {
		ll m1 = 0, m2 = 0;
		for(auto [v, w] : rev[u]) {
			ll res = diam(v) + w;
			if(res > m1) {
				m2 = m1;
				m1 = res;
			}
			else if(res > m2) {
				m2 = res;
			}
		}
		chmax(dm, m1 + m2);
		return m1;
 	};

	ll tot = 0;
	REP(t, cyc.size()) {
		auto &cur = cyc[t];
		int l = cur.size();
		vll res(l);
		ll sum = 0;
		dm = ans = 0;
		REP(i, l) {
			int u = cur[i];
			res[i] = diam(u);
			// cerr<<res[i]<<' ';
		}
		dqpll dq;
		REP(i, l) {
			int u = cur[i];
			ll m = res[i] - sum;
			if(!dq.empty()) {
				chmax(ans, res[i] + sum + dq.front().fir);
			}
			while(!dq.empty() && dq.back().fir <= m) {
				dq.popb();
			}
			dq.pushb(mp(m, i));
			sum += w[u];
		}
		// cerr<<dq.front().fir<<endl;
		REP(i, l) {
			int u = cur[i];
			ll m = res[i] - sum;
			while(!dq.empty() && dq.front().sec <= i) {
				dq.popf();
			}
			if(!dq.empty()) {
				// cerr<<"HI";
				chmax(ans, res[i] + sum + dq.front().fir);
			}
			// dq.pushb(mp(m, i+l));
			sum += w[u];
		}
		tot += max(dm, ans);
		// cerr<<endl;
	}
	cout<<tot;
}