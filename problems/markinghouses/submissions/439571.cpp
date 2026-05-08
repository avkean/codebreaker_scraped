#include <bits/stdc++.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
//#include "bits_stdc++.h"
#define f first
#define s second
#define pb push_back
#define mp make_pair
#define lb lower_bound
#define ub upper_bound
#define input(x) scanf("%d", &x);
#define input2(x, y) scanf("%d%d", &x, &y);
#define input3(x, y, z) scanf("%lld%lld%lld", &x, &y, &z);
#define input4(x, y, z, a) scanf("%lld%lld%lld%lld", &x, &y, &z, &a);
#define print(x, y) printf("%d%c", x, y);
#define show(x) cerr << #x << " is " << x << endl;
#define show2(x,y) cerr << #x << " is " << x << " " << #y << " is " << y << endl;
#define show3(x,y,z) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << endl;
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
using namespace std;
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, srb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<pi, ll> piii;
typedef pair<pi, pi> pii;

ll n, k;
ll const MAXK = 500005;
vector<ll> points;
bool solve(ll x)
{
	vector<ll> segment;
	for (ll i=0; i<n; ++i)
	{
		if (i!=0 && points[i]-points[i-1]<x) segment.back()++;
		else segment.pb(1);
	}
	sort(segment.begin(),  segment.end());
	ll nn = segment.size();
	vector<pi> compress;
	for (ll i=0; i<nn; ++i)
	{
		if (compress.empty() || compress.back().f!=segment[i]) compress.pb(mp(segment[i], 1));
		else compress.back().s++;
	}
	bitset<MAXK> dp;
	for (ll i=1; i<=MAXK; ++i) dp[i] = 0;
	dp[0] = 1;
	for (pi u: compress)
	{
		ll b = u.f, mask = u.s, bit = 0;
		while (mask>=(1LL<<bit))
		{
			mask-=(1LL<<bit);
			dp|=(dp<<((1LL<<bit)*b));
			bit++;
		}
		dp|=(dp<<(mask*b));
	}
	return dp[k];
	
}
int main()
{
	input2(n, k);
	points.resize(n);
	for (ll i=0; i<n; ++i) input(points[i]);
	sort(points.begin(), points.end());
	ll lo = 0, hi = 1e9;
	while (lo!=hi)
	{
		ll mid = (lo+hi+1)/2;
		//mid = 4;
		if (solve(mid)) lo = mid;
		else hi = mid-1;
	}
	print(lo, '\n');
	return 0;
}

