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

const int MAXN = 4e5+5;
const int LOGN = 25;
int n, t;
vpii adj[MAXN];
bool full[MAXN];
int par[MAXN][LOGN];
int dfn[MAXN], cfn[MAXN];
r_pqi emp;

int dfs(int u, int p) {
	int ans = u;
	REP(i, adj[u].size()) {
		int v = adj[u][i].fir;
		int t = dfs(v, u);
		adj[u][i].sec = t;
		ans = min(ans, t);
	}
	sort(all(adj[u]), [](pii a, pii b) {
		return a.sec < b.sec;
	});
	return ans;
}

void dfs2(int u, int p) {
	par[u][0] = p;
	for (int i = 0; i < adj[u].size(); i++) {
		int child = adj[u][i].fir;
		dfs2(child, u);
	}
	dfn[u] = t;
	cfn[t] = u;
	t++;
}

void preprocess() {
	REP(i, 1, LOGN) {
		REP(u, n) {
			if (par[u][i-1] != -1) {
				par[u][i] = par[par[u][i-1]][i-1];
			}
		}
	}
}

int solve(int u) {
	int res = 0;
	RREP(i, LOGN) {
		if (par[u][i] != -1 && full[par[u][i]]) {
			u = par[u][i];
			res += (1 << i);
		}
	}
	full[u] = 0;
	emp.push(dfn[u]);
	return res;
}

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int q;
	cin >> n >> q;
	memset(full, 0, sizeof(full));
	int root = -1;
	REP(i, n) {
		int a;
		cin >> a;
		if(a == 0) {
			root = i;
		}
		else {
			adj[a-1].pushb(mp(i, i));
		}
	}
	memset(par, -1, sizeof(par));
	dfs(root, -1);
	dfs2(root, -1);
	preprocess();
	REP(i, n) {
		emp.push(i);
	}
	REP(i, q) {
		int op, a;
		cin >> op >> a;
		if(op == 1) {
			assert(emp.size() >= a);
			int res;
			REP(a) {
				res = cfn[emp.top()];
				full[res] = 1;
				emp.pop();
			}
			cout << res + 1 << '\n';
		}
		else {
			cout << solve(a-1) << '\n';
		}
	}
}