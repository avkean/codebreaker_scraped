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

ll const mod = 1e9 + 7;
ll n, lab = 0, ans = 0, taken = 0, tot= 0;
pii edges[200005];
ll p2[200005], par[200005], c[200005], siz[200005];
vector<ll> adj[200005];
vector<pi> nxt;
ll find(ll x) {return (par[x]==x?x:par[x] = find(par[x]));}
void unite(ll x, ll y, ll a) 
{
	x = find(x), y = find(y);
	if (x==y) return;
	lab++;
	c[n+lab] = a;
	siz[n+lab] = siz[x] + siz[y];
	//show(siz[n+lab]);
	adj[n+lab].pb(x); adj[n+lab].pb(y);
	par[x] = par[y] = n+lab;
}

void dfs2(ll x)
{
	for (ll u: adj[x])
	{
		if (c[u]==c[x]) dfs2(u);
		else tot += siz[u], nxt.pb(mp(siz[u], u));
	}
}
void dfs(ll x)
{
	//show(x);
	nxt.clear();
	tot = 0;
	for (ll u: adj[x])
	{
		if (c[u]==c[x]) dfs2(u);
		else tot += siz[u], nxt.pb(mp(siz[u], u));
	}
	//show(siz[x]);
	sort(all(nxt));
	//show(c[x]);
	//show(tot);
	pi now = nxt.back();
	if (tot +1 >= now.f*2 - taken)
	{
		// all can pair as biggest group is not a majority
		ans = (ans + p2[c[x]]*(tot-taken-1)%mod)%mod;
		//show(ans);
		return;
	}
	else
	{
		// cannot, cont'd solving the biggest group
		//show(tot-now.f); show(2*p2[c[x]]);
		ans = (ans + 2*p2[c[x]]%mod*(tot-now.f)%mod)%mod;
		//show(ans);
		taken += tot - now.f;
		dfs(now.s);
	}
	
}


int main()
{
	input(n);
	fill(c, c+n+1, -1);
	for (ll i=1; i<=2*n; ++i) par[i] = i, siz[i] = 1;
	p2[0] = 1; for (ll i=1; i<=n+2; ++i) p2[i] = p2[i-1]*2%mod;
	for (ll i=0; i<n-1; ++i) input3(edges[i].s.f, edges[i].s.s, edges[i].f);
	sort(edges, edges +n-1); for (ll i=0; i<n-1; ++i) unite(edges[i].s.f, edges[i].s.s, edges[i].f);
	dfs(n+lab);
	print(ans, '\n');
	
	return 0;
}

