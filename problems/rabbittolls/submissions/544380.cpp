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
typedef __int128 ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;

ll const INF = 1e17;
ll n, m, a, b, c,d;
vector<pii> adj[200005];
pi dist[200005];
bool vis[200005];

int main()
{
	input2(n, m);
	for (ll i=1; i<=n; ++i) dist[i] = mp(INF, INF);
	for (ll i=0; i<m; ++i)
	{
		input4(a, b, c, d);
		adj[a].pb(mp(b, mp(c, d)));
		adj[b].pb(mp(a, mp(c, d)));
	}
	priority_queue<pii, vector<pii>, greater<pii> > pq;
	dist[1] = mp(0, 0);
	pq.push(mp(0, mp(0, 1)));
	while (pq.size())
	{
		ll c = pq.top().s.s;
		pq.pop();
		if (vis[c]) continue;
		vis[c] = 1;
		for (pii u: adj[c])
		{
			if (dist[u.f] > mp(dist[c].f + u.s.f, dist[c].s + u.s.s))
			{
				dist[u.f] = mp(dist[c].f + u.s.f, dist[c].s + u.s.s);
				pq.push(mp(dist[u.f].f, mp(dist[u.f].s, u.f)));
			}
		}
	}
	printf("%lld %lld\n", dist[n].f, dist[n].s);
	return 0;
}

