#include <bits/stdc++.h>
//#include "bits_stdc++.h"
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
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;
ll const INF = 1e13;
ll n, k, l, u, x, y;
vector<ll> adj[300005];
ll siz[300005];
vector<ll> dp[300005];
vector<pi> edges;

ll par[300005], siz1[300005];
ll find(ll x){return ((par[x]==x)?x:par[x] = find(par[x])); }
void unite(ll x, ll y) {if ((x=find(x))!=(y=find(y))) par[x] = y, siz1[y] += siz1[x];}


void dfs(ll x, ll p = -1)
{
	siz[x] = 1;
	for (ll u: adj[x]) if (u!=p) dfs(u, x), siz[x] += siz[u];
	dp[x].assign(k+5, -INF);
	dp[x][1] = siz1[x];
	ll cur = 1;
	for (ll u: adj[x])
	{
		if (u==p) continue;
		cur += siz[u];
		for (ll i=min(k+1, cur); i>0; --i) for (ll j=0; j<=i; ++j) dp[x][i] = max(dp[x][i], dp[u][j] + dp[x][i-j]);
	}
	dp[x][0] = 0;
}
int main()
{
	input4(n ,k, l, u);
	edges.resize(l);
	fill(siz1, siz1+n, 1);
	for (ll i=0; i<n; ++i) par[i] = i;
	for (ll i=0; i<l; ++i) input2(edges[i].f, edges[i].s);
	for (ll i=0; i<u; ++i)
	{
		input2(x, y);
		unite(x, y);
	}
	for (ll i=0; i<l; ++i) 
	{
		adj[find(edges[i].f)].pb(find(edges[i].s));
		adj[find(edges[i].s)].pb(find(edges[i].f));
	}
	dfs(find(0));
	//for (ll i=0; i<n; ++i) show2(find(i), siz1[find(i)]);
	ll ans = 0;
	for (ll j=0; j<=k+1; ++j) ans = max(ans, dp[find(0)][j]);
	print(ans, '\n');
	return 0;
}

