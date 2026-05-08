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

#define FOR1(a) for (int _ = 0; _ < a; ++_)
#define FOR2(i, a) for (int i = 0; i < a; ++i)
#define FOR3(i, a, b) for (int i = a; i < b; ++i)
#define RFOR1(a) for (int _ = (a)-1; _ >= 0; --_)
#define RFOR2(i, a) for (int i = (a)-1; i >= 0; --i)
#define RFOR3(i, a, b) for (int i = (b)-1; i >= a; --i)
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

struct edge {
	int a, b;
	ll c;
	edge(int _a, int _b, ll _c) : a(_a), b(_b), c(_c) {}
	bool operator<(const edge& e) const {
		return c < e.c;
	}
};

const int M = 5e5;
const ll MAX = 1e16;

struct {
	int p;
	ll rmax, gmax, bmax, rmin, gmin, bmin;
} dsu[M];

ll ans = 0;
vpll res;

inline ll calc(ll r1, ll g1, ll b1, ll r2, ll g2, ll b2) {
	return max(abs(r1 - r2), max(abs(g1 - g2), abs(b1 - b2)));
}

int find(int x) {
	if(x == dsu[x].p) return x;
	return dsu[x].p = find(dsu[x].p);
}

void merge(int a, int b) {
	a = find(a);
	b = find(b);
	if (a == b) return;
	dsu[b].p = a;
	dsu[a].rmax = max(dsu[a].rmax, dsu[b].rmax);
	dsu[a].gmax = max(dsu[a].gmax, dsu[b].gmax);
	dsu[a].bmax = max(dsu[a].bmax, dsu[b].bmax);
	dsu[a].rmin = min(dsu[a].rmin, dsu[b].rmin);
	dsu[a].gmin = min(dsu[a].gmin, dsu[b].gmin);
	dsu[a].bmin = min(dsu[a].bmin, dsu[b].bmin);
	ans = max(ans, calc(dsu[a].rmax, dsu[a].gmax, dsu[a].bmax,
		dsu[a].rmin, dsu[a].gmin, dsu[a].bmin));
}

void init(int H, int W, int Q, int S, vvll R, vvll G, vvll B) {
	vector<edge> E;
	REP(i, H) {
		REP(j, W) {
			if (i + 1 < H) {
				E.pushb(edge(i * W + j, (i + 1) * W + j,
					calc(R[i][j], G[i][j], B[i][j], R[i + 1][j], G[i + 1][j], B[i + 1][j])));
			}
			if (j + 1 < W) {
				E.pushb(edge(i * W + j, i * W + j + 1,
					calc(R[i][j], G[i][j], B[i][j], R[i][j + 1], G[i][j + 1], B[i][j + 1])));
			}
		}
	}
	
	sort(all(E));
	REP(i, H * W) {
		dsu[i].p = i;
		dsu[i].rmax = R[i / W][i % W];
		dsu[i].gmax = G[i / W][i % W];
		dsu[i].bmax = B[i / W][i % W];
		dsu[i].rmin = R[i / W][i % W];
		dsu[i].gmin = G[i / W][i % W];
		dsu[i].bmin = B[i / W][i % W];
	}
	int l = E.size();
	REP(i, l) {
		merge(E[i].a, E[i].b);
		res.pushb({E[i].c, ans});
	}
}

bool query(ll C) {
	int pos = upper_bound(all(res), mp(C, MAX)) - res.begin();
	//cerr<<pos<<endl;
	if(pos == 0) return false;
	if(res[pos-1].sec <= C) return false;
	else return true;
	return false;
}

