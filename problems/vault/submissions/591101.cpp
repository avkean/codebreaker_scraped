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
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());


ll m, l, n, offset;
ll dp[500005], a[1005], fi[1005];


void binary_dp(ll v,ll expo, ll c)
{
	ll cap = 0;
	while (expo > 0)
	{
		ll now = min(expo, (1LL << cap));
		expo-=now;
		// do dp here
		if (v < 0)
		{
			for (ll i=-offset; i<=offset + v*now; ++i) if (dp[i + offset - v*now]!= -1e18) dp[i + offset] = max(dp[i + offset] , dp[i + offset - v*now] + c*now);
		}
		else
		{
			for (ll i=offset; i>=-offset + v * now; --i) if (dp[i + offset - v*now]!= -1e18) dp[i + offset] = max(dp[i + offset] , dp[i + offset - v*now] + c*now);
		}
		cap++;
	}
}

int main()
{
	ll m, l;
	cin >> m >> l;
	n = m*2 + 1, offset = m*m;
	for (ll i=0; i<n; ++i) cin >> a[i];
	ll pos = 0, neg = 0;
	for (ll i=0; i<n; ++i) 
	{
		if (i-m > 0) pos += a[i]*(i-m);
		else neg += a[i]*(i-m);
	}
	if (pos < l) {cout << "impossible\n"; return 0;}
	ll val = 0, ans = 0;
	if (pos + neg >= l) // more
	{
		for (ll i=0; i<n; ++i)
		{
			if (i - m <= 0) fi[i] = a[i];
			else fi[i] = min(a[i], (l-val)/(i-m));
			val += fi[i]*(i-m);
			ans += fi[i];
		}
	}
	else // less
	{
		for (ll i=n-1; i>=0; --i)
		{
			if (i-m >= 0) fi[i] = a[i];
			else fi[i] = min(a[i], (val-l)/(m-i));
			val += fi[i]*(i-m);
			ans += fi[i];
		}
	}
	//show(ans);show(val);
	for (ll i=-offset; i<=offset; ++i) dp[i + offset] = (-1e18);
	dp[val - l + offset] = ans;
	for (ll i=0; i<n; ++i)
	{
		// add
		binary_dp(i-m, min(2*m, a[i] - fi[i]), 1);
		// remove
		binary_dp(m-i, min(2*m, fi[i]), -1);
	}
	if (dp[offset] < 0) cout << "impossible\n";
	else cout << dp[offset] << endl;
	return 0;
}

