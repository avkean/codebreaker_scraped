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
typedef __int128 ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;

vector<ll> fenwick(100005,0);

ll ps(ll i)
{
	ll sum=0;
	while (i>0)
	{
		sum+=fenwick[i];
		i-=i&(-i);
	}
	return sum;
}
void update(ll i, ll v)
{
	while (i<=100005)
	{
		fenwick[i]+=v;
		i+=i&(-i);
	}
}
void rangeupdate(ll l, ll r, ll v)
{
	update(l,v);
	update(r+1,-v);
}

ll n, u, v, m;
ll label = 0;
pii path[100005];
vector<ll> adj[100005];
ll in[100005], out[100005], twok[100005][25], dp[100005], dep[100005];
vector<pii> upd[100005];

ll lca(ll x, ll y)
{
	if (x==y) return x;
	if (dep[x] < dep[y]) swap(x, y);
	for (ll k=19; k>=0; --k) if ((dep[x] - dep[y])&(1LL << k)) x = twok[x][k];
	if(x==y) return x;
	for (ll k=19; k>=0; --k) if (twok[x][k]!= twok[y][k]) x = twok[x][k], y = twok[y][k];
	return twok[x][0];
}

void dfs(ll x = 1, ll p = -1)
{
	in[x] = ++label;
	for (ll k=1; k<=19; ++k)
	{
		if (twok[x][k-1]==-1) twok[x][k-1]= -1;
		else twok[x][k] = twok[twok[x][k-1]][k-1];
	}
	for (ll u: adj[x])
	{
		if (u==p) continue;
		dep[u] = dep[x] + 1;
		twok[u][0] = x;
		dfs(u, x);
	}
	out[x] = label;
}

void dfs2(ll x = 1, ll p=-1)
{
	dp[x] = 0;
	for (ll u: adj[x])
	{
		if (u==p) continue;
		dfs2(u, x);
		dp[x] += dp[u];
	}
	rangeupdate(in[x], out[x], dp[x]);
	ll offset = dp[x];
	for (pii u: upd[x])
	{
		//show2(u.f.f, u.f.s);
		dp[x] = max(dp[x], ps(in[u.f.f]) + ps(in[u.f.s]) + u.s - offset);
		//show(dp[x]);
	}
	rangeupdate(in[x], out[x], -dp[x]);
	//show2(x, dp[x]);
}

int main()
{
	input(n);
	for (ll i=0; i<n-1; ++i) 
	{
		input2(u, v);
		adj[u].pb(v);
		adj[v].pb(u);
	}
	input(m);
	for (ll i=0; i<m; ++i) input3(path[i].f.f, path[i].f.s, path[i].s);
	twok[1][0] = -1;
	dep[1] = 1;
	dfs();
	for (ll i=0; i<m; ++i) upd[lca(path[i].f.f, path[i].f.s)].pb(path[i]);
	dfs2();
	print(dp[1], '\n');
	return 0;
}

