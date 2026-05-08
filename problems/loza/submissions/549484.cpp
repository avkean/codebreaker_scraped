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
//typedef __int128 ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;

ll ans = 0;
vector<ll> adj[2000005];
vector<pi> range[2000005];
ll len[2000005], offset[2000005];
string name[2000005];

void dfs(ll x = 1, ll p = -1)
{
	ll child = 0;
	for (ll u: adj[x]) if (u!=p) child++, dfs(u, x);
	offset[x] = 0;
	ll now = 0;
	ll le = (len[x]-1)/2 + 1, ri = (len[x])/2 + 1;
	//show2(x, name[x]);
	if (child==1)
	{
		ans += 3;
		swap(range[adj[x][0]], range[x]);
		swap(offset[x], offset[adj[x][0]]);
	}
	else if (child==2)
	{
		vector<pi> & r1 = range[adj[x][0]]; 
		vector<pi> & r2 = range[adj[x][1]];
		ll h1 = r1.size(), h2 = r2.size();
		vector<pi> & newone = range[x];
		for (ll i=0; i<min(h1, h2); ++i) now = max(now, (r1[h1-i-1].s  + offset[adj[x][0]] - r2[h2-i-1].f - offset[adj[x][1]])/2);
		// small-to-large merging
		if (h1 > h2)
		{
			swap(range[x], range[adj[x][0]]);
			offset[x] = offset[adj[x][0]] - now - 1;
			for (ll i=0; i<h2; ++i) newone[h1-i-1].s = r2[h2-i-1].s + offset[adj[x][1]] + now + 1 - offset[x];
		}
		else
		{
			swap(range[x], range[adj[x][1]]);
			offset[x] = offset[adj[x][1]] + now + 1;
			for (ll i=0; i<h1; ++i) newone[h2-i-1].f = r1[h1-i-1].f + offset[adj[x][0]] - now - 1 - offset[x];
		}
		//for (ll i=0; i<min(h1, h2); ++i)newone.pb(mp(r1[h1-i-1].f - now-1, r2[h2-i-1].s + now+1));
		//for (ll i=h1 - min(h1, h2)-1; i>=0; --i) newone.pb(mp(r1[i].f - now-1, r1[i].s - now-1));
		//for (ll i=h2 - min(h1, h2)-1; i>=0; --i) newone.pb(mp(r2[i].f + now+1, r2[i].s + now+1));
		//reverse(all(newone));
		ans += 2*now + 6;
		//show(now);
	}
	range[x].pb(mp(-le - offset[x], ri - offset[x]));
	//for (pi u: range[x]) show2(u.f, u.s);
	
}

int main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	ll n, p;
	cin >> n;
	for (ll i=1; i<=n; ++i)
	{
		cin >> name[i];
		len[i] = name[i].length();
		if (i > 1) {cin >> p, adj[p].pb(i);}
		ans += len[i]*3 + 6;
	}
	//show(ans);
	dfs();
	print(ans, '\n');
	return 0;
}

