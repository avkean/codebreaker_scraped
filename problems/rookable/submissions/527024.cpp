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

ll const INF = 1e15;
ll r[2005], c[2005], col[2005];

bool byr(ll a, ll b)
{
	return r[a] < r[b];
}

bool byc(ll a, ll b)
{
	return c[a] < c[b];
}
int main()
{
	ll n;
	input(n);
	
	unordered_map<ll, vector<ll> > dr, dc, dcol;
	vector<pi> adj[8*n];
	for (ll i=0; i<n; ++i)
	{
		input3(r[i], c[i], col[i]);
		dr[r[i]].pb(i); dc[c[i]].pb(i); dcol[col[i]].pb(i);
	}
	
	ll maxn  = n-1;
	
	for (pair<ll, vector<ll> > x: dc)
	{
		vector<ll> & idx = x.s;
		sort(all(idx), byr);
		if (idx.size() <2) continue;
		ll prevv = -INF;
		for (ll u : idx)
		{
			if (prevv== -INF || r[prevv] + 1 != r[u]) maxn++;
			//if (prevv !=-INF) show2(r[prevv], r[u]);
			adj[maxn].pb(mp(u, 1LL));
			adj[u].pb(mp(maxn, 0LL));
			prevv = u;
		}
	}
	
	for (pair<ll, vector<ll> > x: dr)
	{
		vector<ll> & idx = x.s;
		sort(all(idx), byc);
		if (idx.size() <2) continue;
		ll prevv = -INF;
		for (ll u : idx)
		{
			if (prevv== -INF || c[prevv] + 1 != c[u]) maxn++;
			//if (prevv !=-INF) show2(c[prevv], c[u]);
			adj[maxn].pb(mp(u, 1LL));
			adj[u].pb(mp(maxn, 0LL));
			prevv = u;
		}
	}


	
	
	for (pair<ll, vector<ll> > x: dcol)
	{
		vector<ll> & idx = x.s;
		if (idx.size() <2) continue;
		maxn++;
		for (ll u : idx)
		{
			adj[maxn].pb(mp(u, 1LL));
			adj[u].pb(mp(maxn, 0LL));
		}
	}
	
	ll ans = 0;
	for (ll i=0; i<n; ++i)
	{
		vector<ll> dist(maxn + 5, INF);
		vector<bool> vis(maxn + 5, 0);
		dist[i] = 0;
		priority_queue<pi, vector<pi>, greater<pi> > pq;
		pq.push(mp(0, i));
		while(pq.size())
		{
			ll now = pq.top().s;
			pq.pop();
			if (vis[now]) continue;
			vis[now] = 1;
			for (pi u: adj[now])
			{
				if (dist[u.f] > dist[now] + u.s) 
				{
					dist[u.f] = dist[now] + u.s;
					pq.push(mp(dist[u.f], u.f));
				}
			}
		}
		for (ll i=0; i<n; ++i) ans = max(ans, dist[i]);
	}
	print(ans, '\n');
	return 0;
}

