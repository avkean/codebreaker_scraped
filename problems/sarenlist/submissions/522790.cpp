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
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;

ll const mod = 1e9 + 7;
ll n, m, k,a , d, lab = 0;
ll link1[100], depth[100], b[100], c[100], pw[100], in[100], out[100], par[100], ans = 0;
vector<ll> adj[100];
void reset() {for (ll i=0; i<=n; ++i) link1[i] = i;}
ll find(ll x) {return (link1[x]==x?x:link1[x] = find(link1[x]));}
void unite(ll x, ll y)
{

	x = find(x), y = find(y);
	if (x==y) return;
	if (depth[x] > depth[y]) swap(x, y);
	link1[y] = x;

	
}

void dfs(ll x, ll p = -1)
{
	in[x] = ++lab;
	for (ll u: adj[x])
	{
		if (u==p) continue;
		depth[u] = depth[x] + 1;
		par[u] = x; 
		dfs(u, x);
	}
	out[x] = lab;
}

ll cal(ll mask)
{
	reset();
	for (ll i=0; i<m; ++i)
	{
		if ((mask&(1LL << i)) == 0) continue;
		ll x = b[i], y = c[i], pt = -1;
		if (depth[x] < depth[y]) swap(x, y);
		pt = x;
		x = par[x];
		while (x!=y)
		{
			if (depth[x] < depth[y]) swap(x, y);
			unite(x, pt);
			x = par[x];
		}

	}
	unordered_set<ll> ss;
	for (ll i=2; i<=n; ++i) {ss.insert(find(i)); }
	return pw[ll(ss.size())];
	
}

int main()
{
	input3(n, m, k);
	pw[0] = 1;
	for (ll i=1; i<100; ++i) pw[i] = pw[i-1]*k%mod; 
	for (ll i=0; i<n-1; ++i)
	{
		input2(a, d);
		adj[a].pb(d);
		adj[d].pb(a);
	}
	for (ll i=0; i<m; ++i) input2(b[i], c[i]);
	par[1] = -1; depth[1] = 0;
	dfs(1);
	for (ll i=1; i<(1LL << m); ++i)
	{
		ll ret = cal(i);
		if (__builtin_popcount(i)%2) ans = (ans + ret)%mod;
		else ans = (ans - ret + mod)%mod;
	}
	//show(pw[n-1]);show(ans);
	ans = (pw[n-1] - ans + mod)%mod;
	print(ans, '\n');
	
	return 0;
}

