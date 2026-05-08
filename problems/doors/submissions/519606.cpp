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
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;


int main()
{
	ll n, m, u, v, ans = 0;
	input2(n, m);
	vector<ll> adj[n];
	vector<ll> deg(n, 0);
	for (ll i=0; i<m; ++i)
	{
		input2(u, v);
		deg[u]++; deg[v]++;
		adj[u].pb(v);
		adj[v].pb(u);
	}
	vector<ll> stk;
	for (ll i=0; i<n; ++i) if (deg[i]==1) stk.pb(i);
	while (stk.size())
	{
		ll x = stk.back();
		stk.pop_back();
		if (!deg[x]) continue;
		for (ll u: adj[x]) if (deg[u])
		{
			deg[u]--;
			if (deg[u]==1) stk.pb(u);
			deg[x] = 0;
			ans++;
			break;
		}
	}
	for (ll i=0; i<n; ++i) if (deg[i]) ans++;
	print(ans, '\n');
}



