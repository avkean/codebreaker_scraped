#include "cousin.h"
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
#define lbound(v, x) (lower_bound(all(v), x) - v.begin())
#define ubound(v, x) (upper_bound(all(v), x) - v.begin())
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

const int N = 2e5+5;
const int LOG = 20;

vi adj[N];
int tin[N], tout[N], depth[N], timer = 0;
vi each[N];

int par[N][LOG];

void dfs(int v) {
    tin[v] = timer++;
	each[depth[v]].pushb(tin[v]);
    REP(i, 1, LOG) {
		if(par[v][i-1] == -1) break;
        par[v][i] = par[par[v][i-1]][i-1];
	}

    for (int u : adj[v]) {
        depth[u] = depth[v] + 1;
        dfs(u);
    }
    tout[v] = timer-1;
}

int jump(int v, int k) {
    for (int i = 0; i < LOG; i++)
        if (k & (1 << i))
            v = par[v][i];
    return v;
}


void init(int n, int P[]) {
	memset(par, -1, sizeof(par));
	REP(i, 1, n) {
		adj[P[i]].pushb(i);
		par[i][0] = P[i];
	}
	depth[0] = 0;
	dfs(0);
}

int count_subtree(int x, int d) {
    auto &vec = each[d];
    return ubound(vec, tout[x]) - lbound(vec, tin[x]);
}

int count_cousins(int v, int k) {
	if (depth[v] < k) return 0;

    int p = jump(v, k);
    int total = count_subtree(p, depth[v]);

    return total - 1;
}
