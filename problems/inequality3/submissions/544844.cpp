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

ll n;
pi lp[100005];
vector<ll> fwtl, fwtp, fwtlp, fwtc;

ll ps(vector<ll> & fenwick, ll i)
{
	ll sum=0;
	while (i>0)
	{
		sum+=fenwick[i];
		i-=i&(-i);
	}
	return sum;
}
void update(vector<ll> & fenwick, ll i, ll v)
{
	while (i<fenwick.size())  
	{
		fenwick[i]+=v;
		i+=i&(-i);
	}
}

int main()
{
	ll ans = 0;
	input(n);
	for (ll i=0; i<n; ++i) input2(lp[i].f, lp[i].s);
	sort(lp, lp+n);
	fwtl.assign(10005, 0); fwtp.assign(10005, 0); fwtlp.assign(10005, 0); fwtc.assign(10005, 0);
	for (ll i=0; i<n; ++i)
	{
		ll l1 =  ps(fwtl, lp[i].s);
		ll l2 = ps(fwtl, 10000) - l1;
		ll p1 = ps(fwtp, lp[i].s);
		ll p2 = ps(fwtp, 10000) - p1;
		ll lp1 = ps(fwtlp, lp[i].s);
		ll lp2 = ps(fwtlp, 10000) - lp1;
		ll c1 = ps(fwtc, lp[i].s);
		ll c2 = ps(fwtc, 10000) - c1;
		ans += (c1-c2)*lp[i].f*lp[i].s + (lp1-lp2) - (p1 - p2)*lp[i].f - (l1-l2)*lp[i].s;
		update(fwtl, lp[i].s, lp[i].f); update(fwtp, lp[i].s, lp[i].s); update(fwtlp, lp[i].s, lp[i].f*lp[i].s); update(fwtc, lp[i].s, 1);
		//show(ans);
	}
	print(ans, '\n');
	return 0;
}

