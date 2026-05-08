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

ll n;
vector<ll> adj[5005], radj[5005];
ll lose[5005], deg[5005];
vector<int> U, V, aa, rr;

vector<ll> find(vector<ll>& source, ll p)
{
	for (ll i=0; i<n; ++i) {adj[i].clear(); radj[i].clear(); deg[i] = 0;}
	for (ll i=0; i<U.size(); ++i)
	{
		if (!lose[U[i]] && !lose[V[i]])
		{
			adj[U[i]].pb(V[i]);
			radj[V[i]].pb(U[i]);
			deg[U[i]]++;
		}
	}
	queue<ll> q;
	vector<ll> ret(n, 0);
	for (ll i=0; i<n; ++i) if (source[i]) {q.push(i);ret[i] = 1;}
	while (q.size())
	{
		ll now = q.front();
		q.pop();
		ret[now] = 1;
		for (ll u: radj[now])
		{
			if (ret[u]) continue;
			deg[u]--;
			if (deg[u]==0 || aa[u]==p) 
			{
				ret[u] = 1;
				q.push(u);
			}
		}
	}
	return ret;
	
}


std::vector<int> who_wins(std::vector<int> a, std::vector<int> r, std::vector<int> u, std::vector<int> v)
{
	n = a.size();
	aa = a, rr = r, U = u, V=  v;
	vector<int> ans(n, 1);
	ll added = 1;
	fill(lose, lose + n, 0);
	while (added)
	{
		//show(1);
		added = 0;
		vector<ll> source(n, 0);
		for (ll i=0; i<n; ++i) if (r[i] && !lose[i]) source[i] = 1;
		source = find(source, 1);
		for (ll i=0; i<n; ++i) if (!lose[i]) source[i]^=1;
		source = find(source, 0);
		for (ll i=0; i<n; ++i) if (source[i]) {added++, ans[i] = 0, lose[i] = 1;}
	}
	
	return ans;
}
