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
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;

ll n, m, u, v, sum = 0;
ll label = -1;
vector<ll> adj[100005];
vector<ll> dp[100005];
vector<ll> nxt[100005];
ll ps1[100005], ps2[100005], in[100005], out[100005];
ll can[100005];
ll status[100005];
ll flag = 1;



bool compare(ll x, ll y)
{
	return in[x] < in[y];
}


void precomp(ll x,ll  p= -1)
{
	in[x] = ++label;
	if (p!=-1) adj[x].erase(find(all(adj[x]), p));
	for (ll u: adj[x]) precomp(u, x);
	dp[x].assign(adj[x].size(), 0);
	out[x] = label;
}

void dfs(ll x, ll p = -1)
{
	sort(all(nxt[x]), compare);
	ll idx = 0;
	ps2[x] = nxt[x].size();
	for (ll u: nxt[x])
	{
		if (in[u] < in[x] || in[u] > out[x]) continue;
		while (idx < adj[x].size() && out[adj[x][idx]] < in[u]) idx++;
		if (idx < adj[x].size()) {dp[x][idx]++; ps1[x]++; ps2[x]--;}
	}
	sum += ps1[x];
	for (ll u: adj[x]) dfs(u, x);
	
}

void reroot(ll x, ll p=-1)
{
	if (sum)can[x] = 0;
	else can[x] = 1;
	for (ll i=0; i<adj[x].size(); ++i)
	{
		sum += -dp[x][i] + ps2[adj[x][i]];
		reroot(adj[x][i], x);
		sum -= -dp[x][i] + ps2[adj[x][i]];
		
	}
}

bool loop(ll x)
{
	if (status[x]==1) return 1;
	if (status[x]==2) return 0;
	status[x] = 1;
	for (ll u: nxt[x]) if (loop(u)) return 1;
	status[x] = 2;
	return 0;
}
int main()
{
	//freopen("gathering.in", "r", stdin);
	//freopen("gathering.out", "w", stdout);
	input2(n, m);
	for (ll i=0; i<n-1; ++i) 
	{
		input2(u, v);
		adj[u].pb(v);
		adj[v].pb(u);
	}
	precomp(1);
	//show(1);
	for (ll i=0; i<m; ++i)
	{
		input2(u, v);
		nxt[u].pb(v);
	}
	fill(status, status+n+1, 0);
	for (ll i=1; i<=n; ++i)
	{
		if (status[i] == 2 || nxt[i].size()==0) continue;
		if (loop(i)) {flag = 0; break;}
	}
	
	dfs(1);
	//show(2);
	reroot(1);
	//show(3);
	for (ll i=1; i<=n; ++i) print(can[i]&flag, '\n');
	return 0;
}

