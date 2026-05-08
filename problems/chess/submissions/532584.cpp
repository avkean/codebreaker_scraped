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
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;

ll n, k, p, x, y, z, a;
map<pi, ll> hh;
unordered_map<ll, ll> r, c;
unordered_map<ll, ll> cntr, cntc;

int main()
{
	input3(n, k, p);
	for (ll i=0; i<k; ++i)
	{
		input3(x, y, z);
		hh[mp(x, y)] = z;
		r[x]^=z, c[y]^=z;
	}
	ll ans = 0;
	//for (pi u: r) show2(u.f, u.s);
	//for (pi u: c) show2(u.f, u.s);
	for (pi u: r) cntr[u.s]++;
	for (pi u: c) cntc[u.s]++; 
	cntr[0] += n - r.size();
	cntc[0] += n - c.size();
	for (pi u: cntr) ans += u.s*cntc[u.f];
	//show(ans);
	while (p--)
	{
		//for (pi u: r) show2(u.f, u.s);
		input4(x, y, z, a);
		ll v = hh[mp(z, a)] = hh[mp(x, y)];
		//show(v);
		hh[mp(x, y)] = 0;
		if (x!=z)
		{
			//show2(x, z);
			//for (pi u: r) show2(u.f, u.s);
			vector<ll> arr;arr.pb(r[x]);arr.pb(r[z]);arr.pb(r[x]^v);arr.pb(r[z]^v);
			//for (pi u: r) show2(u.f, u.s);
			discretize(arr);
			for (ll u: arr) ans -= cntr[u]*cntc[u];
			cntr[r[x]]--;cntr[r[z]]--;
			//for (pi u: r) show2(u.f, u.s);
			//show2(r[x], r[z]);
			r[x]^=v, r[z]^=v;
			//show2(r[x], r[z]);
			cntr[r[x]]++;cntr[r[z]]++;
			for (ll u: arr) ans += cntr[u]*cntc[u];
		}
		if (y!=a)
		{
			vector<ll> arr; arr.pb(c[y]);arr.pb(c[a]);arr.pb(c[y]^v);arr.pb(c[a]^v);
			discretize(arr);
			for (ll u: arr) ans -= cntr[u]*cntc[u];
			//show(ans);
			cntc[c[y]]--;cntc[c[a]]--;
			c[y]^=v, c[a]^=v;
			cntc[c[y]]++;cntc[c[a]]++;
			for (ll u: arr) ans += cntr[u]*cntc[u];
			//show(ans);
		}
		//for (pi u: r) show2(u.f, u.s);
		//for (pi u: c) show2(u.f, u.s);
		//for (pi u: cntr) show2(u.f, u.s);
		//for (pi u: cntc) show2(u.f, u.s);
		print(n*n  - ans, '\n');
	}
}
