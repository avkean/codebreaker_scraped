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
typedef unsigned long long ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;


bool compare(pii a, pii b)
{
	if (a.f.f != b.f.f) return a.f.f < b.f.f;
	return a.f.s > b.f.s;
}
int main()
{
	ll n, f;
	input2(n, f);
	vector<ll> l(n), r(n), p(n);
	vector<pii> q;
	vector<ll> dis;
	q.pb(mp(mp(0, f+1), 0));
	for (ll i=0; i<n;++i)
	{
		input3(l[i], r[i], p[i]);
		dis.pb(l[i]) ; dis.pb(r[i]);
		q.pb(mp(mp(l[i], r[i]), p[i]));
	}
	discretize(dis);
	for (ll i=0; i<n; ++i)
	{
		l[i] = lb(all(dis), l[i])-dis.begin() + 1;
		r[i] = lb(all(dis), r[i])-dis.begin() + 1;
	}
	ll m = dis.size();
	vector<vector<ll> > gain(m + 5, vector<ll> (m+5, 0));
	vector<vector<ll> > dp1(m + 5, vector<ll> (m+5, 0));
	for (ll i=0; i<n; ++i) gain[l[i]][r[i]] += p[i];
	ll ans1 = 0, ans2 = 0;
	for (ll i=1; i<=m; ++i) for (ll j=i; j<=m; ++j) ans1= max(ans1, dp1[i][j] = max(dp1[i-1][j], dp1[i][j-1]) + gain[i][j]);
	vector<ll> dp(n+5, 0);
	sort(all(q), compare);
	for (ll i=n; i>=0; --i)
	{
		dp[i] = q[i].s;
		map<ll, ll> hh;
		ll maxx = 0;
		for (ll j=n; j>i; --j)
		{
			if (q[j].f.s > q[i].f.s) continue;
			auto it = hh.lb(q[j].f.s);
			if(it==hh.end())hh[q[j].f.f] = maxx = max(maxx, dp[j]);
			else hh[q[j].f.f] = maxx = max(maxx, dp[j] +it->s);
			dp[i] = max(dp[i], maxx + q[i].s);
		}
		ans2 = max(ans2, dp[i]);
	}

	printf("%lld %lld", ans1, ans2);
	
	return 0;
}

