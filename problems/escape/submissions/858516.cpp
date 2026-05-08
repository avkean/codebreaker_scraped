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

const ll inf = 1e16;

struct state {
	ll d;
	int u, c;
	friend bool operator<(const state& a, const state& b){
		return a.d > b.d;
	}
};


int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, e, k;
	cin>>n>>e>>k;
	vvpll adj(n);
	REP(i, e) {
		int a, b;
		ll c;
		cin>>a>>b>>c;
		a--, b--;
		adj[a].pushb(mp(b, c));
		adj[b].pushb(mp(a, c));
	}
	vi spec(n, -1);
	REP(i, k) {
		int a, b;
		cin>>a>>b;
		a--, b--;
		spec[a] = i*2;
		spec[b] = i*2+1;
	}
	if(n == 1) {
		cout<<0;
		return 0;
	}
	spec[0] = k*2;
	spec[n-1] = k*2+1;
	int m = (1 << (k+1));
	k = k * 2 + 2;
	vvll dis(k, vll(n, inf));
	REP(i, n) {
		if(spec[i] != -1) {
			r_pqpll pq;
			pq.push(mp(0, i));
			dis[spec[i]][i] = 0;
			// cerr<<i<<' '<<spec[i]<<endl;
			while(!pq.empty()) {
				auto [d, u] = pq.top();
				// cerr<<d<<' '<<u<<endl;
				pq.pop();
				for(auto [v, w] : adj[u]) {
					if(dis[spec[i]][v] > d + w) {
						dis[spec[i]][v] = d + w;
						if(spec[v] == -1) pq.push(mp(d + w, v));
					}
				}
			}
		}
	}
	vvll g(k, vll(k, inf));
	REP(i, k) {
		REP(j, n) {
			if(spec[j] != -1) {
				// cerr<<k<<' '<<spec[j]<<endl;
				g[i][spec[j]] = dis[i][j];
			}
		}
	}
	// REP(i, k) {
	// 	REP(j, k) {
	// 		cerr<<g[i][j]<<' ';
	// 	}
	// 	cerr<<endl;
	// }
	priority_queue<state> pq;
	vvll dp(k, vll(m, inf));
	pq.push({0, k-2, 0});
	dp[k-2][0] = 0;
	while(!pq.empty()) {
		auto [d, u, c] = pq.top();
		// cerr<<d<<' '<<u<<' '<<c<<endl;
		pq.pop();
		REP(i, k) {
			if(i == u) continue;
			int nc = c;
			if(i < k-2) {
				int f = (1 << (i/2));
				// cerr<<u<<' '<<i<<' '<<c<<' '<<f<<endl;
				if(i % 2 == 0) {
					c |= f;
				}
				else if(!(c & f)){
					continue;
				}
			}
			if(dp[i][c] > d + g[u][i]) {
				dp[i][c] = d + g[u][i];
				pq.push({d + g[u][i], i, c});
			}
			c = nc;
		}
	}
	// REP(i, k) {
	// 	REP(j, m) {
	// 		cout<<dp[i][j]<<' ';
	// 	}
	// 	cout<<endl;
	// }
	ll ans = inf;
	REP(j, m) {
		chmin(ans, dp[k-1][j]);
	}
	cout<<(ans == inf ? -1 : ans);
}