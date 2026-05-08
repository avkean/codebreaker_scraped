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

int main()
{
	ll n, t, x, y;
	input2(n, t);
	vector< ll> combi(n);
	vector<ll> hh1(t);
	vector<ll> upd[n+1];
	ll h1 = 1, h2 =1;
	for (ll i=0; i<t; ++i)
	{
		hh1[i] = rnd();
		input2(x, y);
		x--; y--;
		upd[x].pb(hh1[i]);
		upd[y+1].pb(hh1[i]);
	}
	for (ll i=0; i<n; ++i)
	{
		for (ll u: upd[i]) h1^=u;
		combi[i] = h1;
	}
	unordered_map<ll , vector<ll> > save;
	for (ll i=0; i<n; ++i) save[combi[i]].pb(i);
	pi l = mp(LLONG_MAX, LLONG_MAX), r = mp(-LLONG_MAX, -LLONG_MAX);
	ll cnt = 0, cnt2 = 0;
	vector<ll> ss[n+5], ee[n+5];
	
	for(pair<ll , vector<ll> > u: save)
	{
		cnt++;
		if (u.s.size() > 1) l = min(l, mp(u.s[0], cnt));
		if (u.s.size() > 1) r = max(r, mp(u.s.back(), cnt));
		for (ll j=0; j<u.s.size()-1; ++j)
		{
			ss[u.s[j]+1].pb(cnt2);
			ee[u.s[j+1]].pb(cnt2++);
		}
	}
	vector<ll> now;
	vector<ll> par;
	if (l.s == r.s) par.pb(0);
	vector<bool> ok(cnt2, 0);
	// delay choosing 
	for (ll i=0; i<n; ++i)
	{
		for (ll u: ss[i]) now.pb(u);
		for (ll u: ee[i])
		{
			if (ok[u]) continue;
			par.pb(i);
			while (now.size())
			{
				ok[now.back()] = 1;
				now.pop_back();
			}
			break;
		}
	}
	if (par.size()%2) par.pb(n-1);
	print(ll(par.size()/2), '\n');
	for (ll i=0; i<par.size()/2; ++i) printf("%lld %lld\n", par[i]+1, par[i+par.size()/2]);
	return 0;
}

