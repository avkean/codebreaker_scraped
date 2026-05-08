#include <bits/stdc++.h>
//#include "bits_stdc++.h"
//#include <initializer_list>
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
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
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

ll const INF = 1e13;
ll a[505][505];
vector<pii> edges;
ll dist[505][505];
bool compare(pii a, pii b) {return a.f < b.f;}

int main()
{
	ll n, ans = 0;
	input(n);
	for (ll i=1; i<=n; ++i) for (ll j=1; j<=n; ++j) 
	{
		
		input(a[i][j]);
		dist[i][j] = ((i==j)?0:INF);
		edges.pb(mp(a[i][j], mp(i, j)));
	}
	sort(all(edges), compare);
	
	for (pii u: edges)
	{
		ll x = u.s.f, y = u.s.s;
		if (dist[x][y] == u.f) continue;
		if (dist[x][y] < u.f) {print(-1LL, '\n'); return 0;}
		ans += u.f;
		dist[x][y] = u.f;
		dist[y][x] = u.f;
		for (ll i=1; i<=n; ++i) for (ll j=1; j<=n; ++j) dist[i][j]= min(dist[i][j], dist[i][x] + dist[x][j]);
		for (ll i=1; i<=n; ++i) for (ll j=1; j<=n; ++j) dist[i][j]= min(dist[i][j], dist[i][y] + dist[y][j]);
	}
	print(ans, '\n');

	return 0;
}
