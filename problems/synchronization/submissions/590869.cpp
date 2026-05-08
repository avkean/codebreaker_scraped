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
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

vector<ll> adj[100005];
ll siz[100005], head[100005], in[100005], conv[100005], id=  0, par[100005], ans[100005], offset[100005], state[100005];
set<ll> ban[100005];
pi edges[100005];

void precomp(ll x = 1, ll p = -1)
{
	siz[x] = 1;
	for (ll u: adj[x]) if (u!=p) {par[u] = x, precomp(u, x); siz[x] += siz[u];}
}

void dfs(ll x = 1, ll p  =-1, ll root = 1)
{
	head[x] = root;
	in[x] = ++id;
	conv[in[x]] = x;
	ban[head[x]].insert(in[x]);
	if (adj[x].size()==1 && adj[x][0]==p) return;
	if (adj[x][0]==p) swap(adj[x][1], adj[x][0]);
	for (ll i=1; i<adj[x].size(); ++i) if (adj[x][i]!=p && siz[adj[x][0]] < siz[adj[x][i]]) swap(adj[x][0], adj[x][i]);
	dfs(adj[x][0], x, root);
	for (ll i=1; i<adj[x].size(); ++i) if (adj[x][i]!=p) dfs(adj[x][i], x, adj[x][i]);
}

ll find_par(ll x)
{
	//show(x);
	ll h = head[x];
	if (ban[h].empty() || *ban[h].begin() > in[x]) return find_par(par[h]);
	return conv[*(--ban[h].ub(in[x]))];
}



int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin.exceptions(ios::badbit | ios::failbit);
	ll n, m, q;
	cin >> n >> m >> q;
	for (ll i=1; i<n; ++i)
	{
		ll u, v;
		cin >> u >> v;
		edges[i] = mp(u, v);
		adj[u].pb(v);
		adj[v].pb(u);
	}
	precomp(); dfs();
	for (ll i=1; i<=n; ++i) ans[i] = 1, offset[i] = state[i] = 0;
	for (ll i=1; i<n; ++i) { if (in[edges[i].f] > in[edges[i].s]) swap(edges[i].f, edges[i].s);}
	while (m--)
	{
		ll idx;
		cin >> idx;
		ll u = edges[idx].f, v = edges[idx].s;
		//show2(u, v);
		if (state[v]) // disconnect
		{
			ll p = find_par(v);
			//show(1);
			//show(p);
			ans[v] = offset[v] = ans[p];
			ban[head[v]].insert(in[v]);
		}
		else // connect
		{
			ll p = find_par(u);
			//show(0);
			//show(p);
			ll neww = ans[p] + ans[v] - offset[v];
			ans[p] = ans[v] = neww;
			ban[head[v]].erase(in[v]);
			
		}
		state[v]^=1;
	}
	while (q--)
	{
		ll u;
		cin >> u;
		cout << ans[find_par(u)] << endl;
	}
	return 0;
}

