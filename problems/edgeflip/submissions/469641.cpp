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
using namespace std;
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

ll n, q, t, x, y;
vector<pi> adj[200005];
bool state[200005];
pi direction[200005];
// BIT
vector<ll> fenwick(200005,0);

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
	while (i<=n+2)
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

// LCA

ll label = 0;
ll twok[200005][25], depth[200005], in[200005], out[200005];
 
ll lca(ll a, ll b)
{
	if (a==b) return a;
	if (depth[a]<depth[b]) swap(a,b);
	for (ll i=0; i<20; ++i) if ((depth[a]-depth[b])& (1<<i)) a=twok[a][i];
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


bool valid(ll x, ll y)
{
	ll lc = lca(x,y);
	if (depth[y]-depth[lc] != ps(in[y])-ps(in[lc])) return 0;
	return (ps(in[x])-ps(in[lc])==0 );
	
}
void dfs(ll from, ll to)
{
	in[to] = ++label;
	for (ll i=1; i<20; ++i)
	{
		if (twok[to][i-1]==-1) twok[to][i] = -1;
		else twok[to][i] = twok[twok[to][i-1]][i-1];
	}
	for (pi u: adj[to])
	{
		if (u.f==from) continue;
		depth[u.f]  = depth[to] + 1;
		twok[u.f][0] = to;
		if (to!=direction[u.s].f) {swap(direction[u.s].f, direction[u.s].s); state[u.s] = 0;}
		else state[u.s] = 1;
		dfs(to, u.f);
	}
	out[to] = label;
}


int main()
{
	input(n);
	for (ll i=0; i<n-1; ++i)
	{
		input2(direction[i].f, direction[i].s)
		adj[direction[i].f].pb(mp(direction[i].s, i));
		adj[direction[i].s].pb(mp(direction[i].f, i));
	}
	twok[0][0] = -1;
	depth[0] = 0;
	dfs(-1, 0);
	for (ll i=0; i<n-1; ++i) if (state[i]) rangeupdate(in[direction[i].s], out[direction[i].s], 1);
	input(q);
	while (q--)
	{
		input(t);
		if (t==1)
		{
			input(x);
			//show2(in[direction[x].s], out[direction[x].s]);
			if (state[x]) rangeupdate(in[direction[x].s], out[direction[x].s], -1);
			else rangeupdate(in[direction[x].s], out[direction[x].s], 1);
			state[x] = !state[x];
		}
		else
		{
			input2(x,y);
			if (valid(x,y)) cout << "Yes" << endl;
			else cout << "No" << endl;
		}
	}
	
	return 0;
}
