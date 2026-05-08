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

ll n,m, x, y ,z;
vector<pi> adj[100005], radj[100005];
// GCD by euclidean algorithm
//inline ll gcd(ll a, ll b) {return ((min(a, b)==0)?max(a, b):gcd(max(a, b)%min(a,b), min(a,b)));}

// Korsaraju's Algorithm for SCC
bool visited[100005];
ll cp[1100005];
vector<ll> post;
void dfs(ll x) {
    if (visited[x]) return;
    visited[x] = true;
    for (pi u: adj[x]) {
        dfs(u.f);
    }
    post.pb(x);
}
 
void scc(ll x, ll p) {
    visited[x] = true;
    cp[x] = p;
    for (pi u: radj[x]) {
        if (!visited[u.f]) scc(u.f, p);
    }
 
}


// Build Bridge Tree (dfs tree)
ll ans[100005], dist[100005];
void dfs2(ll x)
{
	visited[x] = 1;
	for (pi u: adj[x])
	{
		if (cp[u.f]!=cp[x]) continue;
		if (visited[u.f]) ans[cp[x]] =  gcd(ans[cp[x]], abs(dist[x] - dist[u.f] + u.s)); // found loop, interval is distance of the loop
		else dist[u.f] = dist[x] + u.s, dfs2(u.f); // found tree edges
		
	}
}

int main()
{
	input2(n,m);
	for (ll i=0; i<m; ++i)
	{
		input3(x,y, z);
		adj[x].pb(mp(y, z));
		radj[y].pb(mp(x, z));
	}
	fill(visited, visited+n+1, 0);
	for (ll i=1; i<=n; ++i) if (!visited[i]) dfs(i);
	fill(visited, visited+n+1, 0);
	reverse(all(post));
	for (ll u: post) if (!visited[u]) { scc(u, u);}
	fill(visited, visited+n+1, 0);
	fill(ans, ans+n+1, 0);
	fill(dist, dist+n+1, 0);
	for (ll i=1; i<=n; ++i) if (!visited[i]) dfs2(i);
	for (ll i=1; i<=n; ++i)
	{
		if (!ans[cp[i]]) print(-1LL, '\n') //no loop in scc 
		else print(ans[cp[i]], '\n') 
	}
	
	
	return 0;
}
