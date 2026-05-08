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
typedef __int128 ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;

ll const mod = 998244353;
bool fail = 0;
bool vis[500005];
ll t, n, u,m,  v, tin[500005], low[500005], dp[500005], pre[500005], timer = 0, cnt[500005];

vector<ll> adj[500005], adj2[500005];


void dfs(ll v, ll p = -1)
{
	cnt[v] = 0;
	vis[v] = 1;
	tin[v] = low[v] = timer++;
	bool skip = 0;
	for (ll u: adj[v])
	{
		if (u==p && !skip) {skip = 1; continue;}
		if( vis[u]) 
		{
			low[v] = min(low[v], tin[u]);
			if (tin[u] > tin[v]) cnt[v]--;
			else cnt[v]++;
		}
		else
		{
			dfs(u, v);
			cnt[v] += cnt[u];
			low[v] = min(low[v], low[u]);
			if (low[u] > tin[v]) // (u, v) is a bridge
			{
				adj2[u].pb(v);
				adj2[v].pb(u);
				//show2(u, v);
			}
		}
	}
	if(cnt[v] > 1) fail = 1;
}

void dfsdp(ll v, ll p=-1)
{
	//show(v);
	dp[v] = 1;
	vis[v] = 1;
	ll cnt = 0;
	for (ll u: adj2[v])
	{
		if (u==p) continue;
		dfsdp(u, v);
		dp[v] = dp[v]*dp[u]%mod;
		cnt++;
	}
	dp[v] = dp[v]*pre[cnt+ ll(p!=-1) ]%mod;
}

int main()
{
	pre[0] = pre[1] = 1;
	for (ll i=2; i<500005; ++i) pre[i] = (pre[i-1] + pre[i-2]*(i-1)%mod)%mod;
	input(t);
	while (t--)
	{
		fail = 0;
		ll ans = 1;
		input2(n, m);
		for (ll i=1; i<=n; ++i) adj[i].clear(), adj2[i].clear(), vis[i] = 0, dp[i] = 0;
		for (ll i=1; i<=m; ++i)
		{
			input2(u, v);
			adj[u].pb(v);
			adj[v].pb(u);
		}
		dfs(1);
		if (fail) {print(0LL, '\n'); continue;}
		fill(vis, vis + n+ 1, 0);
		for (ll i=1; i<=n; ++i)
		{
			if(vis[i]) continue;
			dfsdp(i);
			ans = ans * dp[i] % mod;
		}
		print(ans, '\n');
		
		
	}
	return 0;
}
