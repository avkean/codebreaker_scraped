#include <bits/stdc++.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
//#include "bits_stdc++.h"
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
typedef __int128  sll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;

ll const INF = 1e18;
vector<ll> adj[101005];
ll dist[101005];
bool visited[101005];
void solve()
{
	//show("new");
	ll f, e;
	input2(f, e);
	vector<pi> lift(e);
	vector<ll> node;
	node.pb(0), node.pb(f-1);
	//show(1);
	for (ll i=0; i<e; ++i) input2(lift[i].s, lift[i].f);
	//show(2);
	for (ll i=0; i<e; ++i) for (ll j=lift[i].s; j<f; j+=lift[i].f) {node.pb(j);}
	//show(3);
	discretize(node);
	ll n = node.size();
	for (ll i=0; i<n+e; ++i) adj[i].clear();
	for (ll i=0; i<e; ++i)
	{
		for (ll j=lift[i].s; j<f; j+=lift[i].f) 
		{
			ll ind = lb(node.begin(), node.end(), j)-node.begin();
			adj[n+i].pb(ind);
			adj[ind].pb(n+i);
		}
	}
	//show(1);
	fill(dist, dist+n+e, INF);
	fill(visited, visited+n+e, 0);
	dist[0] = 0;
	priority_queue<pi, vector<pi>, greater<pi> > pq;
	pq.push(mp(0, 0));
	while (pq.size())
	{
		ll now = pq.top().s;
		pq.pop();
		if (visited[now]) continue;
		visited[now] = true;
		//show(now);
		for (ll u: adj[now])
		{
			if (dist[u]>dist[now])
			{
				dist[u] = dist[now];
				pq.push(mp(dist[u], u));
			}
		}
		if (now<n-1 && dist[now+1]>dist[now] + node[now+1] - node[now])
		{
			dist[now+1] = dist[now] + node[now+1] - node[now];
			pq.push(mp(dist[now+1], now+1));
		}
		if (now<n && now>0 && dist[now-1]>dist[now] + node[now] - node[now-1])
		{
			dist[now-1] = dist[now] + node[now] - node[now-1];
			pq.push(mp(dist[now-1], now-1));
		}
	}
	//for (ll i=0; i<n; ++i) show2(node[i], dist[i]);
	ll floor = 0, maxx = 0;
	for (ll i=0; i<n-1; ++i)
	{
		ll l = dist[i], r = dist[i+1];
		ll dif = node[i+1]-node[i];
		ll now = (l + r + dif)/2;
		if (now>maxx)
		{
			maxx = now;
			floor = node[i]  + abs(now - l);
		}
	}
	printf("%lld %lld\n", maxx, floor);

}
int main()
{
	ll t;
	input(t);
	while (t--) solve();
	return 0;
}
