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
ll n, x, y, z, c, answer = 0;

// Preprocess tree
vector<pi> adj[100005];
ll twok[100005][25], depth[100005], dist[100005], in[100005], out[100005];
ll label = -1;
void dfs(ll p, ll now)
{
	in[now] = ++label;
	for (ll i=1; i<=20; ++i)
	{
		if (twok[now][i-1] ==-1) twok[now][i] = -1;
		else twok[now][i] = twok[twok[now][i-1]][i-1]; 
	}
	for (pi u: adj[now])
	{
		if (p==u.f) continue;
		depth[u.f] =depth[now] + 1;
		dist[u.f] = dist[now] +u.s;
		twok[u.f][0] = now;
		dfs(now, u.f);
	}
	out[now] = label;
	
}
ll lca(ll a, ll b)
{
	if (a==b) return a;
	if (depth[a]<depth[b]) swap(a,b);
	for (ll i=0; i<=20; ++i) if ((depth[a]-depth[b])& (1<<i)) a=twok[a][i];
	if (a==b) return a;
	for (ll k=20; k>=0; k--)
	{
		if (twok[a][k]!=twok[b][k])
		{
			a=twok[a][k]; b = twok[b][k];
		}
	}
	return twok[a][0]; 
}



bool comparevt(ll x, ll y)
{
	return in[x] < in[y];
}
// build virtual tree
ll ans = LLONG_MAX;
ll now = 0, ind = -1;
unordered_map<ll, ll> s;
vector<ll> node, path;
vector<pi> vtadj[100005];
ll dp[100005], counter[100005];
void dfs2(ll x)
{
	dp[x] = 0;
	if (s.find(x)!=s.end()) counter[x] = s[x];
	else counter[x] = 0;
	for (pi u: vtadj[x])
	{
		dfs2(u.f);
		dp[x] += dp[u.f] + u.s*counter[u.f];
		counter[x] += counter[u.f];
	}
}



void reroot(ll x)
{
	//show2(x, now);
	if (s.find(x)!=s.end() && now < ans) ans = now, ind = x;
	else if (s.find(x)!=s.end() && now==ans) ind = min(ind,x);
	for (pi u: vtadj[x])
	{
		ll prevv=  now;
		now += (c-2*counter[u.f])*u.s;
		reroot(u.f);
		now = prevv;
	}
	
}
int main()
{
	input(n);
	for (ll i=0; i<n-1; ++i)
	{
		input3(x,y,z);
		adj[x].pb(mp(y,z));
		adj[y].pb(mp(x,z));
	}
	depth[1] = 0;
	dist[1] = 0;
	twok[1][0] = -1;
	dfs(-1, 1);
	ll m;
	input(m);
	for (ll i=0; i<m; ++i)
	{
		ans = LLONG_MAX;
		now = 0;
		s.clear();
		input(c);
		node.resize(c);
		path.clear();
		for (ll j=0; j<c; ++j) {input(node[j]); s[node[j]]++;}
		sort(node.begin(), node.end(), comparevt);
		node.resize(unique(node.begin(),node.end()) - node.begin());
		ll newc = node.size();
		for (ll j=0; j<newc-1; ++j) node.pb(lca(node[j], node[j+1]));
		sort(node.begin(), node.end(), comparevt);
		node.resize(unique(node.begin(),node.end()) - node.begin());
		ll root = node[0];
		path.pb(root);
		//show(1);
		for  (ll j=0; j<node.size(); ++j) vtadj[node[j]].clear();
		for (ll j=0; j<node.size(); ++j)
		{
			ll now = node[j];
			while(in[now] > out[path.back()]) path.pop_back();
			ll parent = path.back();
			ll len = dist[now] - dist[parent];
			if (parent==now) continue;
			vtadj[parent].pb(mp(now, len));
			path.pb(now);
			
		}
		//show(1);
		
		dfs2(root);
		now = dp[root];
		//show(1);
		reroot(root);
		print(ind, '\n');
	}
	return 0;
}
