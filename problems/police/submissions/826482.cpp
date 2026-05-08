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

const int N = 1e6;

int n, m, num = 0, tp = 0, cnt = 0;
vi edge[N], adj[N];
int low[N], dfn[N], stk[N], scc[N];
// the nodes that are on the current path
bitset<N> in_stack;

void tarjan(int u) {
	low[u] = dfn[u] = num++, stk[tp++] = u, in_stack[u] = 1;
	REP(i, edge[u].size()) {
		int v = edge[u][i];
		if(dfn[v] == -1) {
			tarjan(v);
			low[u] = min(low[u], low[v]);
		}
		else if(in_stack[v]) {
			low[u] = min(low[u], dfn[v]);
		}
	}
	if (dfn[u] == low[u]) {
		//cerr<<cnt<<' '<<u<<' '<<stk[tp-1]<<endl;
		do {
			tp--;
			scc[stk[tp]] = cnt;
			in_stack[stk[tp]] = 0;
		} while (stk[tp] != u);
		cnt++;
	}
}

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	memset(low, -1, sizeof(low));
	memset(dfn, -1, sizeof(dfn));
	cin>>n>>m;
	REP(i, m) {
		int a, b;
		cin>>a>>b;
		edge[a-1].pushb(b-1);
	}
	REP(i, n) {
		if(dfn[i] == -1) {
			tarjan(i);
		}
	}
	vi head(cnt, 0);
	REP(i, n) {
		head[scc[i]]++;
	}
	REP(u, n) {
		for(int v : edge[u]) {
			if(scc[u] != scc[v]) {
				adj[scc[u]].pushb(scc[v]);
				head[scc[v]] = 0;
			}
		}
	}
	ll ans = -1;
	REP(i, cnt) {
		if(head[i]) {
			if(ans != -1) {
				cout<<0;
				return 0;
			}
			ans = i;
		}
	}
	cout<<head[ans]<<'\n';
	REP(i, n) {
		if(scc[i] == ans) {
			cout<<i+1<<' ';
		}
	}
}