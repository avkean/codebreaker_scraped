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

ll n, m, q, temp, u, v, f, g;
vector<ll> fenwick(1000005, 0);
ll query(ll i)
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
	while (i<m+10)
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


vector<ll> adj[200005];
ll twok[200005][25], depth[200005], ps[200005];
char c;


set<pii> city;

void dfs(ll x= 1, ll p= -1)
{
	//show(x);
	ps[x] = 0;
	for (ll k=1; k<20; k++)
	{
		if (twok[x][k-1]==-1) twok[x][k] = -1;
		else twok[x][k] = twok[twok[x][k-1]][k-1];
	}
	for (ll u: adj[x])
	{
		if (p==u) continue;
		depth[u] = depth[x] + 1;
		twok[u][0] = x;
		dfs(u, x);
	}
}


ll kpar(ll x, ll k)
{
	for (ll i=0; i<20; ++i) if (k& (1<<i)) x=twok[x][i];
	return x;
}
 
ll lca(ll a, ll b)
{
	if (a==b) return a;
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

 


ll sp(ll x, ll y)
{
	return depth[x] + depth[y] - 2*depth[lca(x, y)];
}


int main()
{
	input3(n, m, q);
	vector<pii> tem;

	for (ll i=1; i<=m; ++i) 
	{
		input(temp);
		if (tem.size()  &&tem.back().s == temp) tem.back().f.s = i;
		else tem.pb(mp(mp(i, i), temp));
	}
	for (pii u: tem) city.insert(u);
	for (ll i=0; i<n-1; ++i)
	{
		input2(u, v);
		adj[u].pb(v);
		adj[v].pb(u);
	}
	depth[1] = 0, twok[1][0] = -1;
	dfs();
	while (q--)
	{
		//show(q);
		cin >> c;
		if (c=='t')
		{
			input3(f, g, u);
			auto it = (--city.ub(mp(mp(f, LLONG_MAX), LLONG_MAX)));
			vector<pii> add;
			for (;it != city.end();)
			{
				if(it->f.f > g) break;
				ll minn = max(f, it->f.f), maxx = min(it->f.s, g);
				if (minn <= maxx) rangeupdate(minn, maxx, -sp(u, it->s) + ps[it->s]);
				if (it->f.f <= f-1) add.pb(mp(mp(it->f.f, f-1), it->s));
				if (it->f.s >= g+1) add.pb(mp(mp(g+1, it->f.s), it->s));
				it = city.erase(it);
			}
			rangeupdate(f, g, - ps[u]);
			city.insert(mp(mp(f, g), u));
			for (pii u: add) city.insert(u);
		}
		else if (c=='e')
		{
			input2(f, g);
			ps[f]+=g;
		}
		else
		{
			input(temp);
			ll where = (--city.ub(mp(mp(temp, LLONG_MAX), LLONG_MAX)))->s;
			ll ans = query(temp) + ps[where];
			print(ans, '\n');
		}
		//for (pii u: city) show3(u.f.f, u.f.s, u.s);
	}
	return 0;
}

