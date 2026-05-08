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

// Abridged Statement: Given graph, find minimum no. of edges added to make graph SCC

ll n, m, x, y;
ll visited[100005], done[100005], match[100005];
ll cp[100005], in[100005], out[100005], sink[100005];
vector<ll> adj[100005], radj[100005], sccadj[100005], bptadj[100005];
stack<ll> post;
vector<ll> cplist, le, ri;
vector<pi> ans;


// Kosaraju's Algorithm for SCC

void dfs(ll x) {
    if (visited[x]) return;
    visited[x] = true;
    for (ll u: adj[x]) {
        dfs(u);
    }
    post.push(x);
}
 
void scc(ll x, ll p) {
    done[x] = true;
    cp[x] = p;
    for (ll u: radj[x]) {
        if (done[u]) {
            if (cp[u] != p) {
                sccadj[cp[u]].pb(cp[p]);
            }
            continue;
        }
        scc(u, p);
    }
}

// Build Bipartite Graph

void dfs2(ll x, ll src)
{
	if (out[x]==0) sink[x] = x; // this is sink
	if (sink[x] != 0) {bptadj[src].pb(sink[x]); return;} // sink is found already
	for (ll u: sccadj[x])
	{
		dfs2(u, src);
		sink[x] = sink[u];
	}
	
}

int main()
{
	input2(n, m);
	for (ll i=1; i<=n; ++i) visited[i] = done[i] = in[i] = out[i] = sink[i]=  match[i] = 0;
	for (ll i=0; i<m; ++i)
	{
		input2(x, y);
		x++; y++;
		adj[x].pb(y);
		radj[y].pb(x);
	}
	// Run SCC
	for (ll i = 1; i <= n; ++i) dfs(i);
	while (!post.empty()) {
		ll x = post.top();
		post.pop();
		if (done[x]) continue;
		cplist.pb(x);
		scc(x, x);
	}
	if (cplist.size()==1) // already a SCC
	{
		print(0LL, '\n');
		exit(0);
	}
	ll cnt0 = 0, cnt1 = 0;
	// Process resulting DAG 
	ll anyl = -1, anyr = -1;
	for (ll u: cplist) for (ll v: sccadj[u]) in[v]++, out[u]++;
	for (ll u: cplist) if (in[u]==0) cnt0++, dfs2(u, u);
	for (ll u: cplist) if (out[u]==0) cnt1++;
	// MCBM (fake lollz)
	vector<pi> bptedges;
	for (ll u: cplist) if (in[u]==0)
	{
		for (ll v: bptadj[u])
		{
			if (!match[u] && !match[v])
			{
				anyl = u, anyr = v;
				bptedges.pb(mp(u, v));
				match[u] = match[v] = 1;
				break;
			}
		}
	}

	for (ll i=0; i<bptedges.size(); ++i)  ans.pb(mp(bptedges[i].s, bptedges[(i+1)%ll(bptedges.size())].f));
	// Handle unmatched sources and sinks
	for (ll u: cplist) if (in[u]==0 && !match[u]) le.pb(u);
	for (ll u: cplist) if (out[u]==0 && !match[u]) ri.pb(u);

	// Now connect unmatched sources and sinks
	for (ll i=0; i<le.size(); ++i)
	{
		ll u = le[i];
		ll v = (i < ri.size()) ? ri[i] : anyr;
		ans.pb(mp(v, u));
	}
	for (ll i=le.size(); i<ri.size(); ++i) ans.pb(mp(ri[i], anyl));

	print(ll(ans.size()), '\n');
	//assert(ll(ans.size()) == max(cnt0, cnt1));
	for (pi u: ans) printf("%lld %lld\n", u.f-1, u.s-1);

	return 0;
}
