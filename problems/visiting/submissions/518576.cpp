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

ll n, k, u, v, c, ans = 0;
vector<pi> adj[200005];
ll dist[200005];
ll twok[200005][25];
ll depth[200005], in[200005], out[200005], maxdist[200005];
bool can[200005];
ll label = 0;

void dfs(ll p, ll node)
{
	in[node] = ++label;
	for (pi u: adj[node])
	{
		if (p==u.f) continue;
		dist[u.f] = dist[node]+u.s;
		twok[u.f][0] = node;
		depth[u.f] = depth[node]+1;
		dfs(node, u.f);
	}
	out[node] = label;
	
}
ll kpar(ll x, ll k)
{
	for (ll i=0; i<20; ++i)
	{
		if (k& (1<<i)) 
		{
			x=twok[x][i];
		}
	}
	return x;
}

ll lca(ll a, ll b)
{
	if (depth[a]<depth[b]) swap(a,b);
	a = kpar(a, depth[a]-depth[b]);
	if (a==b) return a;
	for (ll k=19; k>=0; k--)
	{
		if (twok[a][k]!=twok[b][k])
		{
			a=twok[a][k]; b = twok[b][k];
		}
	}
	return twok[a][0];
	
}

ll sp(ll a, ll b){return dist[a] + dist[b] - 2*dist[lca(a,b)];}


bool compare(ll a, ll b){return in[a] < in[b];}

ll find_diameter(ll x, ll p = -1)
{
	ll ret = 0;
	maxdist[x] = -1e13;
	if (can[x]) maxdist[x] = dist[x];
	for (pi u: adj[x])
	{
		if(u.f ==p) continue;
		ret = max(ret, find_diameter(u.f, x));
		if (maxdist[x] != -1e13 && maxdist[u.f] !=-1e13) ret = max(ret, maxdist[x] + maxdist[u.f] - 2*dist[x]);
		maxdist[x] = max(maxdist[x], maxdist[u.f]);
	}
	return ret;
}

int main()
{
	input2(n, k);
	vector<ll> go(k);
	for (ll i=0; i<k; ++i) {input(go[i]); can[go[i]] = 1;}
	for (ll i=0; i<n-1; ++i)
	{
		input3(u, v, c);
		adj[u].pb(mp(v,c));
		adj[v].pb(mp(u,c));
	}
	depth[0] = 0;
	twok[0][0] = -1;
	dist[0] = 0;
	dfs(-1, 0);
	for (ll k=1; k<20; k++)
	{
		for (ll x=0; x<n; ++x)
		{
			if (twok[x][k-1]==-1) twok[x][k]  = -1;
			else twok[x][k] = twok[twok[x][k-1]][k-1];
		}
	}
	sort(all(go), compare);
	ans += sp(go[0], go.back());
	for (ll i=1; i<k; ++i) ans += sp(go[i-1], go[i]);
	//show(ans);
	print(ans - find_diameter(0), '\n');
	return 0;
}

