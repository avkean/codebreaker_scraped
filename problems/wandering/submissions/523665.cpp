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
#define show4(x,y,z, a) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << " " << #a << " is " << a << endl;
#define all(x) x.begin(), x.end()
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
#define FOR(i, x, n) for (ll i =x; i<=n; ++i) 
#define RFOR(i, x, n) for (ll i =x; i>=n; --i) 
using namespace std;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;

ll n, u, v;
vector<ll> adj[200005];
ll maxx[200005], ans[200005];
map<pi, ll> dp;

ll dfsdp(ll x, ll val, ll p = -1)
{
	if (dp.count(mp(x,val))) return dp[mp(x, val)];
	ll ret =1;
	for (ll u: adj[x]) if (u!=p && u <= val) ret += dfsdp(u, val, x);
	return dp[mp(x, val)] = ret;
}
void dfs(ll x = 1, ll p = -1)
{
	if (x!=1) ans[x] += dfsdp(x, maxx[x], p);
	for (ll u: adj[x])
	{
		if (u==p) continue;
		ans[u] = ans[x];
		maxx[u] = max(x, maxx[x]);
		if (u <= maxx[x]) ans[u] -= dfsdp(u, maxx[x], x);
		dfs(u, x);
	}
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
	maxx[1] = ans[1] = 0;
	dfs();
	for (ll i=2; i<=n; ++i) print(ans[i], ' ');
	return 0;
}
