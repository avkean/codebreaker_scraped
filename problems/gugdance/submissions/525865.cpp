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

ll n, x, vis[500005], adj[500005], ans[500005];
vector<ll> path;

void dfs(ll x, ll p)
{
	if (vis[x]) return;
	vis[x] = 1;
	path.pb(x);
	dfs(adj[x], p);
}

bool compare(vector<ll> & a, vector<ll> & b)
{
	return a.size() < b.size();
}

int main()
{
	input(n);
	for (ll i=0; i<n;++i) input(adj[i]);
	vector<vector<ll> > cc;
	for (ll i=0; i<n; ++i)
	{
		if (vis[i]) continue;
		path.clear();
		dfs(i, i);
		if (path.size()%2) {for (ll i=0; i<path.size(); ++i) ans[path[i]] = path[(i+(path.size()+1)/2)%path.size()];}
		else {cc.pb(path);}
	}
	sort(all(cc), compare);
	for (ll i=0; i<cc.size(); i+=2)
	{
		for (ll j=0; j<cc[i].size(); ++j) ans[cc[i][j]] = cc[i+1][j];
		for (ll j=0; j<cc[i+1].size(); ++j) ans[cc[i+1][j]] = cc[i][(j+1)%cc[i].size()];
	}
	for (ll i=0; i<n; ++i) print(ans[i], ' ');
	return 0;
}

