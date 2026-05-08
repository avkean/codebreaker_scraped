#include <bits/stdc++.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
//#include "bits_stdc++.h"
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
// general
ll x, k, n, s,t, d, counter, a, b;
vector<ll> adj[400005];
vector<ll> human;

// UFDS
ll link1[400005], size1[400005] = {1};
ll find(ll x) {return ((link1[x]!=x)?link1[x] = find(link1[x]): x);}
bool same(ll x, ll y){return find(x)==find(y);}
void unite(ll x, ll y)
{
	x = find(x), y=  find(y);
	if (x==y) return;
	if (size1[x]<size1[y]) swap(x,y);
	link1[y] = x;
	size1[x]+=size1[y];
}

// 2k decomposition LCA

ll twok[400005][25], depth[400005];
ll kpar(ll x, ll k)
{
	for (ll i=19; i>=0; --i) if (k& (1<<i)) x=twok[x][i];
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

void dfs(ll p, ll node)
{
	for (ll u: adj[node])
	{
		if (u==p) continue;
		depth[u] = depth[node]+1;
		twok[u][0] = node;
		dfs(node, u);
	}
}


void init2k()
{	
    twok[1][0]= -1;
	depth[1] = 0;
	dfs(-1, 1); // dfs to fill up twok[x][0]
	for (ll k=1; k<20; k++)
	{
		for (ll x=1; x<=counter; ++x)
		{
			if (twok[x][k-1]==-1) continue;
			twok[x][k] = twok[twok[x][k-1]][k-1];
		}
	}
}

ll sp(ll from, ll to)
{
	return depth[from]+ depth[to]- 2*depth[lca(from, to)];
}
ll walk(ll from, ll to, ll unit)
{
	ll lc = lca(from, to);
	if (depth[from] - depth[lc]>=unit) return kpar(from, unit);
	ll leftover = unit - (depth[from] - depth[lc]);
	ll upby = (depth[to]-depth[lc])-leftover;
	return kpar(to, upby);
}




int main()
{
	input4(n,x ,k,d );
	counter = n;
	for (ll i=0; i<n-1; ++i)
	{
		input2(s,t);
		++counter;
		adj[s].pb(counter);
		adj[counter].pb(s); 
		adj[t].pb(counter);
		adj[counter].pb(t);
		// counter is dummy node to double length of path
		
	}
	for (ll i=0; i<k; ++i)
	{
		input(s);
		human.pb(s);
	}
	
	// precompute connected component
	for (ll i=1; i<=counter; ++i) link1[i] = i;
	vector<ll> dist(counter+1, -1);
	queue<ll> q;
	for (ll u: human) {q.push(u); dist[u] = 0;}
	while (q.size())
	{
		ll now = q.front();
		q.pop();
		if (dist[now]+1>x) continue;
		for (ll u: adj[now])
		{
			unite(now, u);
			if (dist[u]==-1)
			{
				dist[u] = dist[now]+1;
				q.push(u);
			}
		}
	}
	init2k();
	while (d--)
	{
		input2(a,b);
		//show(sp(a,b));
		//show2(walk(a,b, x), walk(b,a, x));
		if (sp(a,b)<=2*x || same(walk(a, b, x), walk(b,a, x))) cout << "YES" << endl;
		else cout << "NO" << endl;
	}
	
	
	
	return 0;
}
