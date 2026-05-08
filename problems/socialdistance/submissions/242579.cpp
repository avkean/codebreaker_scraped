#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
#define FOR(i, a, b) for(ll i = (ll)(a); i <= (ll)(b); i++)
#define DEC(i, a, b) for(ll i = (ll)(a); i >= (ll)(b); i--)
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<ll, pi> ipi;
typedef pair<pi, pi> pipi;
#define mp make_pair
#define f first
#define s second
typedef vector<ll> vi;
typedef vector<pi> vpi;
typedef vector<pii> vpii;
#define pb push_back
#define pf push_front
#define all(v) v.begin(), v.end()
#define size(v) (ll) v.size()
#define disc(v) sort(all(v)); v.resize(unique(all(v)) - v.begin());
#define memset(x, v) memset(x, v, sizeof x)
#define INF (const ll) (1e9 + 100)
#define LLINF (const ll) 1e18
#define mod (const ll) (1e9 + 7)
#define fastio ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define sandybridge __attribute__((optimize("Ofast"), target("arch=sandybridge")))
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());    //can be used by calling rng() or shuffle(A, A+n, rng)
inline ll rand(ll x, ll y) { ++y; return (rng() % (y-x)) + x; } //inclusive

// https://docs.google.com/presentation/d/1GM0umf1ieP9P36Hsk-V1IrbyKK-urLUEzkN-iW1_DKw/edit#slide=id.g1c1d2b59017_0_344

ll t, n, a, b, u, v, L, P, h[100005], pre[100005], pos[100005], cnt, dep[100005], p[100005][20];
pi leaf[100005];
vi adj[100005];
bool ans, out;

ll findLh(ll x, ll p, ll d) {
	if (x == b) L = d;
	ll res = -1;
	for (auto it:adj[x]) if (it != p) res = max(res, findLh(it, x, d+1));
	return h[x] = res+1;
}

ll findP(ll x, ll p, ll top) {
	ll num = 0, res = -1;
	multiset<ll> ms; ms.insert(-2);
	for (auto it:adj[x]) if (it != p) ms.insert(h[it]);
	for (auto it:adj[x]) if (it != p) {
		ms.erase(ms.find(h[it]));
		ll d = findP(it, x, max(*--ms.end()+2, top+1));
		if (d+1 >= L) num++;
		res = max(res, d);
		ms.insert(h[it]);
	}
	if (((top >= L) + num) >= 3) P = x;
	return res+1;
}

pi dfs(ll x, ll par, ll d) {
	pre[x] = ++cnt;
	dep[x] = d;
	p[x][0] = par; FOR(i, 1, 16) if (p[x][i-1] != -1) p[x][i] = p[p[x][i-1]][i-1];
	pi res = pi(-1, x);
	for (auto it:adj[x]) if (it != par) res = max(res, dfs(it, x, d+1));
	pos[x] = cnt;
	return leaf[x] = pi(res.f+1, res.s);
}

ll kpar(ll x, ll k) {
	FOR(i, 0, 16) if (k&(1<<i) and x != -1) x = p[x][i];
	return (x == -1 ? P : x);
}

inline bool insubtree(ll x, ll y) {
	return pre[x] <= pre[y] and pre[y] <= pos[x];
}

bool solve() {
	cin >> n >> a >> b;
	FOR(i, 1, n) adj[i].clear();
	FOR(i, 1, n-1) {
		cin >> u >> v;
		adj[u].pb(v);
		adj[v].pb(u);
	}
	findLh(a, -1, 0);
	P = -1; findP(a, -1, 0);
	if (P == -1) return 0;
	
	FOR(i, 1, n) FOR(j, 0, 16) p[i][j] = -1;
	cnt = 0;
	dfs(P, -1, 1);
	
	FOR(i, 1, n) {
		ll na = leaf[a].s, nb = kpar(b, leaf[a].f);
		if (insubtree(nb, na)) return 1;
		a = nb, b = na;
	}
	return 0;
}

int main() {
	fastio; cin >> t;
	FOR(i, 1, t) cout << (solve() ? "HAI" : "IIE") << "\n";
}