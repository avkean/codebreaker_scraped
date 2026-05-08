#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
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
using namespace __gnu_pbds;
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;
#define ordered_set tree<pi, null_type, less<pi>, rb_tree_tag, tree_order_statistics_node_update>


ll const MAXN = 80010;
// Ordered_set in Segment Tree

ll firstdelay[MAXN];
ll delay[MAXN];
struct node {
    ll s, e, m; 
    ordered_set val;
    node * l, * r; 
    node(ll S, ll E) { 
        s = S, e = E, m = (s + e) / 2;
		for (ll i=s; i<=e; ++i) val.insert(mp(delay[i], i));
        if (s != e) { 
            l = new node(s, m); 
            r = new node(m + 1, e); 
        }
    }
    void update(ll X, ll V) { 
		val.erase(val.find(mp(delay[X], X)));
		val.insert(mp(V, X));
        if (s !=e)
		{
            if (X <= m) l -> update(X, V); 
            else r -> update(X, V); 
		}
    }
    ll query(ll S, ll E, ll V) {
        if (s == S && e == E) return (e-s+1) - val.order_of_key(mp(V, -1LL));
        else if (E <= m) return l -> query(S, E, V);
        else if (S >= m + 1) return r -> query(S, E, V);
        else return l -> query(S,m, V) + r -> query(m + 1, E, V);
    }
}* root;



// Tree with HLD
ll hld_label = -1;
vector<ll> adj[MAXN];
ll depth[MAXN], siz[MAXN], heavyp[MAXN], parent[MAXN], in[MAXN], out[MAXN];
void dfs_size(ll p, ll node) // hld pre-order + subtree size
{
	if (adj[node].size()>=2 && adj[node][0]==p) swap(adj[node][0], adj[node][1]);
	siz[node]=1;
	for (ll& u: adj[node])
	{
		if (u==p) continue;
		depth[u] = depth[node]+1;
		parent[u] = node;
		dfs_size(node, u);
		siz[node] += siz[u];
		if (siz[u]>siz[adj[node][0]]) swap(adj[node][0], u); // order heavy edge together
	}
}
// heavyp = next ancester with conseutive path (as in sgtree) to current node
void dfs_hld(ll p, ll node) 
{
	hld_label++;
	in[node] = hld_label;
	for (ll& u: adj[node])
	{
		if (u==p) continue;
		if (u==adj[node][0]) heavyp[u] = heavyp[node]; // trace the topmost vertice in the path
		else heavyp[u] = u; // for light vertice, this is simply itself
		dfs_hld(node, u);
	}
	out[node] = hld_label;

}

ll query_hld(ll a, ll b, ll val)
{
	ll ret = 0;
	while (heavyp[a]!=heavyp[b]) 
	{
		if (depth[heavyp[a]]<depth[heavyp[b]]) swap(a,b);
		ret += root->query(in[heavyp[a]], in[a], val); // do range operation here
		a = parent[heavyp[a]];
	}
	// already reach lca
	if (in[a]>in[b]) swap(a,b);
	ret += root->query(in[a], in[b], val); // 
	return ret;
}

int main()
{
	ll n, q, a, b , c;
	input2(n,q);
	for (ll i=1; i<=n; ++i) input(firstdelay[i]);
	for (ll i=0; i<n-1; ++i)
	{
		ll x, y;
		input2(x,y);
		adj[x].pb(y);
		adj[y].pb(x);
	}
	depth[1] = 0;
	heavyp[1] = 1;
	dfs_size(-1, 1);
	dfs_hld(-1, 1);
	for (ll i=1; i<=n; ++i) delay[in[i]] = firstdelay[i];
	root = new node(0, n-1);
	while (q--)
	{
		input3(a, b, c);
		if (a==0)
		{
			root->update(in[b], c);
			delay[in[b]] = c;
		}
		else
		{
			ll lo = -1, hi = 1e8 + 1;
			while (lo!=hi)
			{
				ll mid = (lo+hi+1)/2;
				if (query_hld(b, c, mid) >= a) lo = mid;
				else hi = mid-1;
			}
			if (lo==-1) printf("invalid request!\n");
			else print(lo, '\n');
		}
	}
	return 0;
}

