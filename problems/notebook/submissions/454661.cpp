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
ll const INF = 1e13;

int main()
{
	ll n, m, s, t, x, y, a;
	input4(n, m, s, t);
	vector<pi> adj[n];
	for (ll i=0; i<m; ++i) 
	{
		input3(x, y, a);
		adj[x].pb(mp(y, a));
		adj[y].pb(mp(x,a));
	}
	vector<ll> dist(n, INF);
	vector<bool> visited(n, false);
	dist[t] = 0;
	queue<ll> q;
	q.push(t);
	while (q.size())
	{
		ll x = q.front();
		q.pop();
		if (visited[x]) continue;
		visited[x] = true;
		for (pi u: adj[x])
		{
			if (dist[u.f]>dist[x]+1)
			{
				dist[u.f] = dist[x]+1;
				q.push(u.f);
			}
		}
	}
	if (dist[s]==INF) {print(-1LL, '\n'); return 0;}
	if (s==t) {print(0LL, '\n'); return 0;}
	queue<ll> q1;
	q1.push(s);
	vector<ll> num(n, INF);
	visited.assign(n, false);
	num[s] = 0;
	vector<ll> prevv(n, INF);
	prevv[dist[s]] = 0;
	while (q1.size())
	{
		ll x = q1.front();
		q1.pop();
		if (visited[x]) continue;
		visited[x] = true;
		if (prevv[dist[x]] < num[x]) continue;
		for (pi u: adj[x])
		{
			if (dist[u.f]!=dist[x]-1) continue;
			if (num[u.f]>u.s)
			{
				num[u.f] = u.s;
				q1.push(u.f);
				prevv[dist[u.f]] = min(prevv[dist[u.f]], u.s);
			}
		}
	}
	string ans = "";
	for (ll i=dist[s]-1; i>=0; --i) ans += to_string(prevv[i]);
	cout << ans << endl;
	return 0;
}
