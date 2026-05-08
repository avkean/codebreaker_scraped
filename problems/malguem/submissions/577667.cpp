#include <bits/stdc++.h>
//#include "includeall.h"
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
#define endl '\n'
#define f first
#define s second
#define pb push_back
#define mp make_pair
#define lb lower_bound
#define ub upper_bound
#define input(x) scanf("%lld", &x);
#define input2(x, y) scanf("%lld%lld", &x, &y);
#define input3(x, y, z) scanf("%lld%lld%lld", &x, &y, &z);
#define input4(x, y, z, a) scanf("%lld%lld%lld%lld", &x, &y, &z, &a);
#define print(x, y) printf("%lld%c", x, y);
#define show(x) cerr << #x << " is " << x << endl;
#define show2(x,y) cerr << #x << " is " << x << " " << #y << " is " << y << endl;
#define show3(x,y,z) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << endl;
#define all(x) x.begin(), x.end()
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
#define FOR(i, x, n) for (ll i =x; i<=n; ++i) 
#define RFOR(i, x, n) for (ll i =x; i>=n; --i) 
using namespace std;
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
//typedef __int128 ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;

ll nn;
vector<ll> adj[500005];
vector<int> aa, b;
ll tim = 0;
ll in[500005], out[500005], twok[500005][25], depth[500005];

vector<pi> pre, post;

void dfs(ll x = 1, ll p = -1)
{
	for (ll k=1; k<=20; ++k)
	{
		if (twok[x][k-1]==-1) twok[x][k] = -1;
		else twok[x][k] = twok[twok[x][k-1]][k-1];
	}
	in[x] = ++tim;
	pre.pb(mp(tim, x));
	for (ll u: adj[x]) if (p!=u) depth[u] = depth[x] +1, twok[u][0] = x, dfs(u, x);
	out[x] = ++tim;
	post.pb(mp(tim, x));
	
}

ll lca(ll x, ll y)
{
	if (x==y) return 0;
	if (depth[x] < depth[y]) swap(x, y);
	for (ll i=0; i<=20; ++i) if ((depth[x] - depth[y])&(1LL << i)) x = twok[x][i];
	if (x==y) return x;
	for (ll i=20; i>=0; --i) if (twok[x][i]!=twok[y][i]) x = twok[x][i], y = twok[y][i];
	return twok[x][0];
}

ll find(ll child, ll par)
{
	for (ll i=0; i<=20; ++i) if ((depth[child]- depth[par]-1)&(1LL << i)) child = twok[child][i];
	return child;
}


void send_A(std::vector<int>& A);
void send_B(std::vector<int>& B);
int query_min(int x, int l, int r);

ll query_pre(ll from, ll to)
{
	ll ret = nn;
	ll lo = nn, hi = -1;
	for (ll i=0; i<nn; ++i) if (in[aa[i]] >= from) {lo = i; break;}
	for (ll i=0; i<nn; ++i) if (in[aa[i]] <= to) hi = i;
	if (lo <= hi) ret = query_min(1, lo+1, hi+1);
	return ret;
	
}

ll query_post(ll from, ll to)
{
	ll ret = nn;
	ll lo = nn, hi = -1;
	for (ll i=0; i<nn; ++i) if (out[b[i]] >= from) {lo = i; break;}
	for (ll i=0; i<nn; ++i) if (out[b[i]] <= to) hi = i;
	if (lo <= hi) ret = query_min(2, lo+1, hi+1);
	return ret;
}


void start_game(int N, int M, std::vector<int> R, std::vector<int> S)
{
	ll n, m;
	nn = n = N, m = M;
	pre.clear(); post.clear();
	aa.clear(); b.clear();
	tim = 0;
	for (ll i=1; i<=n; ++i) adj[i].clear();
	for (ll i=0; i<n-1; ++i) {adj[R[i]].pb(S[i]), adj[S[i]].pb(R[i]);}
	depth[1] = 0; twok[1][0] = -1;
	dfs();
	sort(all(pre)); sort(all(post));
	for (pi u: pre) aa.pb(u.s); for (pi u: post) b.pb(u.s);
	send_A(aa); send_B(b);
}

int find_mex(int u, int v)
{
	if (out[u] > out[v]) swap(u, v);
	ll loc = lca(u, v);
	ll ans = nn;
	if (loc==v) // special case: line
	{
		ans = min(ans, query_post(1, in[u])); // outside b4
		ans = min(ans, query_post(out[v]+1, tim)); // right chain and outside ltr
		ans = min(ans, query_pre(in[u] + 1, out[v])); // left chain
	}
	else
	{
		ll nxt = find(v, loc);
		ans = min(ans, query_post(1, in[u]-1));// // outside b4 and left chain
		ans = min(ans, query_pre(in[u]+1, in[nxt]-1)); // middle chain
		ans = min(ans, query_post(in[nxt]+1, in[v])); // left chain
		ans = min(ans, query_pre(in[v] + 1, tim)); // right chain
		ans = min(ans, query_post(out[loc] + 1, tim)); // outside ltr
	}
	return ans;

}
