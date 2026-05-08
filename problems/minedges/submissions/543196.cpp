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

ll const INF = 1e13;
vector<ll> adj[100005];
ll dist[100005][2];

bool bylayer(pi a, pi b)
{
	if (a.f + a.s == b.f + b.s) return a.f < b.f; // same layer
	return a.f + a.s < b.f + b.s; // dif layer
}

void solve()
{
	//show(1);
	ll n, m, u, v;
	input2(n, m);
	for (ll i=1; i<=n; ++i) adj[i].clear();
	for (ll i=1; i<=n; ++i) dist[i][0] = dist[i][1] = INF;
	for (ll i=0; i<m; ++i)
	{
		input2(u, v);
		adj[u].pb(v);
		adj[v].pb(u);
	}
	dist[1][0] = 0;
	queue<pi> q;
	q.push(mp(1, 0));
	while (q.size())
	{
		ll c = q.front().f, mo = q.front().s;
		q.pop();
		for (ll u: adj[c])
		{
			if (dist[u][!mo] > dist[c][mo] + 1)
			{
				dist[u][!mo] = dist[c][mo] + 1;
				q.push(mp(u, !mo));
			}
		}
	}
	vector<pi> par;
	set<pi> par2;
	for (ll i=1; i<=n; ++i) 
	{
		if (dist[i][0]==INF || dist[i][1]==INF) {print(n-1, '\n'); return;}
		par.pb(mp(min(dist[i][0], dist[i][1]), max(dist[i][0], dist[i][1])));
		//show2(dist[i][0], dist[i][1]);
	}
	sort(all(par), bylayer);
	ll carry = 1; par2.insert(par[0]);
	ll i = 1, ans = 0;
	while (i < n)
	{
		ll imax = i;
		while (imax + 1 < n && par[imax+1]==par[i]) imax++;
		ll siz = imax - i + 1;
		// connect with previous 
		if (par2.find(mp(par[i].f -1, par[i].s-1))!=par2.end() && carry <= siz) // Case 1: connect with previous layer
		{
			ans += siz;
		}
		else // Case 2: connect with previous within same layer
		{
			ans += max(siz, carry);
			carry = siz;
		}
		
		// end of the chain, no more in same layer:(
		if (imax == n-1 || par[imax+1] != mp(par[i].f + 1, par[i].s - 1))
		{
			if (par[i].f +1 == par[i].s) ans += (carry+1)/2; // special case
			else ans += carry; // connect with previous layer 
			carry = 0;
		}
		par2.insert(par[i]);
		i = imax + 1;
	}
	print(ans, '\n');
	
	
	
}

int main()
{

	ll t;
	input(t);
	while (t--) solve();
	return 0;
}
