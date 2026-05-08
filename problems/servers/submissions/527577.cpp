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
typedef __int128 ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;

// general
ll n, q, a, b;
ll ans[500005];
char t;
vector<pii> que, que2[500005];

bool compare(pii a, pii b)
{
	return a.f.s < b.f.s;
}



// centroid decomposition D&C

ll const MAXN = 5e5;
ll sub[MAXN], lvl[MAXN], par[MAXN], goup[MAXN][25];
pi down[MAXN][25], up[MAXN][25];
vector<pi> upc[MAXN];
vector<pi> V[MAXN];
ll dfs1(int u, int p, int l) {
	sub[u] = 1; // Subtree size is 1
	for (pi v : V[u]) {
		if (lvl[v.f] != -1) continue; // Already added to centroid tree
		if (v.f == p) continue;
		sub[u] += dfs1(v.f, u, l); // Increase size of subtree
	}
	return sub[u];
}
ll dfs2(int u, int p, int n) { // Pass in the size of the subtree
	for (pi v : V[u]) {
		if (lvl[v.f] != -1) continue; // Already added to centroid tree
		if (v.f != p && sub[v.f] > n / 2) {
			return dfs2(v.f, u, n); // DFS to that node
		}
	}
	return u; // No child has size more than n/2, hence you are the centroid
}

void dfs3(ll u, ll p, ll cent, ll st, ll end, ll l) // down
{
	down[u][l] = mp(st, end);
	upc[cent].pb(mp(st, end));
	for (pi v: V[u])
	{
		if (v.f == p || lvl[v.f] !=-1 || v.s <= end) continue;
		dfs3(v.f, u, cent, st, v.s, l);
	}
	
}

void dfs4(ll u, ll p, ll cent, ll st, ll end, ll l) // up
{
	up[u][l] = mp(st, end);
	for (pi v: V[u])
	{
		if (v.f == p || lvl[v.f] !=-1 || v.s >= st) continue;
		dfs4(v.f, u, cent, v.s, end, l);
	}
}
// Building from node u, with a parent p and level l
void build(int u = 1, int p = -1, int l = 0) {
	int n = dfs1(u, p, l); // Find the size of each subtree
	int cent = dfs2(u, p, n); // Find the centroid
	if (p == -1) p = cent; // Parent of root is yourself
	par[cent]  = p; // Set the parent of centroid to the previous centroid
	lvl[cent] = l;
	goup[cent][l] = cent;
	for (ll i=l-1; i>=0; --i) goup[cent][i] = (goup[cent][i+1]==-1)?-1:par[goup[cent][i+1]]; // update 2k decomp
	for (pi v: V[cent])
	{
		if (lvl[v.f] != -1) continue;
		dfs3(v.f, cent, cent, v.s, v.s, l);
		dfs4(v.f, cent, cent, v.s, v.s,l);
	}
	for (pi v : V[cent]) {
		if (lvl[v.f] != -1) continue;
// If we have already added to centroid then we ignore
		build(v.f, cent, l + 1); // Recursively build each subtree
	}
}


// BIT for PURQ
vector<ll> fenwick(MAXN,0);
 
ll ps(ll i)
{
	if (i==0) return 0;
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
	while (i<MAXN)
	{
		fenwick[i]+=v;
		i+=i&(-i);
	}
}

ll query(ll l, ll r)
{
	return ps(r) - ps(l-1);
}

bool compare2(pi a, pi b)
{
	return a.s < b.s;
}

int main()
{
	input2(n, q);
	for (ll i=1; i<=n+q-1; ++i)
	{
		cin >> t;
		if (t=='S')
		{
			input2(a, b);
			V[a].pb(mp(b, i));
			V[b].pb(mp(a, i));
		}
		else if (t=='Q')
		{
			input2(a, b);
			que.pb(mp(mp(a, b), i));
		}
		else
		{
			input(a);
			que.pb(mp(mp(a, i), -1LL));
		}
	}
	for (ll i=1; i<=n; ++i) for (ll k=0; k<=20; ++k) lvl[i] = par[i] = -1, goup[i][k] = -1, down[i][k] = up[i][k] = mp(-1LL, -1LL);
	build();
	for (ll i=0; i<q; ++i)
	{
		//show(i);
		if (que[i].s==-1)
		{
			ans[i] = 1;
			ll now = que[i].f.f, end = que[i].f.s;
			que2[now].pb(mp(mp(-1LL, end), i));
			for (ll j=lvl[now]-1; j>=0; --j)
			{
				if (up[now][j] == mp(-1LL, -1LL) || end <= up[now][j].s) continue;
				que2[goup[now][j]].pb(mp(mp(up[now][j].s, end), i));
				ans[i]++;
			}
		}
		else
		{
			ll x = que[i].f.f, y = que[i].f.s, end = que[i].s;
			if (x==y) {ans[i] = -69; continue;} // can
			for (ll j=20; j>=0; --j)
			{
				//show2(goup[now][j], goup[y][j]);
				if (goup[x][j]!=goup[y][j] || goup[x][j]==-1) continue;
				if (lvl[x] == j) // now is parent of y
				{
					if (up[y][j] !=mp(-1LL, -1LL) && up[y][j].s < end) ans[i] = -69;
					else ans[i] = -68;
				}
				else if (lvl[y]==j) // y is parent of now
				{
					if (down[x][j] !=mp(-1LL, -1LL) && down[x][j].s < end) ans[i] = -69;
					else ans[i] = -68;
				}
				else // other
				{
					//show2(up[now][j].f, up[now][j].s);
					//show2(down[y][j].f, down[y][j].s);
					if (up[y][j] !=mp(-1LL, -1LL) && up[y][j].s < down[x][j].f && down[x][j] !=mp(-1LL, -1LL) && down[x][j].s < end) ans[i] = -69;
					else ans[i] = -68;
				}
				break;
			}
			 
			
		}
	}
	//for (ll i=0; i<q; ++i) show(ans[i]);
	// offline query
	for (ll i=1; i<=n; ++i)
	{
		//show(i);
		sort(all(que2[i]), compare);
		sort(all(upc[i]), compare2);
		//for (pi u: upc[i]) show2(u.f, u.s);
		ll idx = 0;
		vector<ll> undo;
		for (pii u: que2[i])
		{
			while (idx < upc[i].size() && upc[i][idx].s < u.f.s)
			{
				update(upc[i][idx].f, 1);
				undo.pb(upc[i][idx].f);
				idx++;
			}
			ans[u.s] += idx - ps(u.f.f);
		}
		for (ll u: undo) update(u, -1);
		
	}
	for (ll i=0; i<q; ++i) 
	{
		if (ans[i] < 0) cout << ((ans[i]==-69)?"yes":"no") << endl;
		else cout << ans[i] << endl;
	}
	return 0;
}
