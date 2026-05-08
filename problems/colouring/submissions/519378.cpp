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

ll n, m, q,a, b, v, d, c;
vector<ll> adj[100005];
pi state[20][100005];
pi ans[100005];


int main()
{
	input2(n, m);
	for (ll i=0; i<=10; ++i) for (ll j=1; j<=n; ++j) ans[j] = state[i][j] = mp(LLONG_MIN, 0);
	for (ll i=0; i<m; ++i)
	{
		input2(a, b);
		adj[a].pb(b);
		adj[b].pb(a);
	}
	input(q);
	for (ll i=0; i<q; ++i)
	{
		input3(v, d, c);
		state[d][v] = max(state[d][v], mp(i, c));
	}
	for (ll i=10; i>0; --i)
	{
		for (ll j=1; j<=n; ++j)
		{
			ans[j] = max(ans[j], state[i][j]);
			for (ll u: adj[j]) state[i-1][u] = max(state[i-1][u], state[i][j]);
		}
	}
	for (ll j=1; j<=n; ++j) ans[j] = max(ans[j], state[0][j]);
	for (ll i=1; i<=n; ++i) print(ans[i].s, '\n');
	
	return 0;
}

