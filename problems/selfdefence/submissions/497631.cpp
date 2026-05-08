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
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;
ll const mod = 1e9 + 7;
string med;
ll last[3005][2], dp[3005][3005][2], ps[3005][3005][2], psx[3005][3005][2];
ll a = -1, b = -1, n, m, k;

int main()
{
	input3(n, m, k);
	cin >> med;
	med = ".." + med;
	for (ll i=2; i<=n+1; ++i)
	{
		if (med[i]=='A') last[i][0] = b, a = i;
		else if (med[i]=='B') last[i][1] = a, b = i;
		else last[i][0] = b, last[i][1] = a;
	}
	for (ll i=0; i<=n+1; ++i) for (ll j=0; j<=k+1; ++j) for (ll x=0; x<2; ++x) dp[i][j][x] = ps[i][j][x] = psx[i][j][x] = 0;
	dp[1][1][0] = dp[1][1][1] = ps[1][1][0] = ps[1][1][1] = psx[1][1][0] = psx[1][1][1] = 1;
	for (ll i=2; i<=n+1; ++i)  for (ll j=1; j<=k+1; ++j)
	{
		if (med[i]!='B')
		{
			ll fa = last[i][0];
			ll lo = max(fa, max(1LL, i - m + 1)), hi = i-1;
			//show2(lo, hi);
			if (lo<=hi && hi > 0) dp[i][j][0] = (dp[i][j][0] + (ps[hi][j][1] - ps[lo-1][j][1] + mod)%mod)%mod;
			lo = max(fa, max(1LL, i - m - j + 2)), hi = i-m;
			//show2(lo, hi);
			if (lo<=hi && hi > 0) assert(j-2-(hi-lo) >= 0),  dp[i][j][0] = (dp[i][j][0] + (psx[hi][j-1][1] - psx[lo-1][j-2-(hi-lo)][1] + mod)%mod)%mod;
			
		}
		if (med[i]!='A')
		{
			ll fa = last[i][1];
			ll lo = max(fa, max(1LL, i - m + 1)), hi = i-1;
			//show2(lo, hi);
			if (lo<=hi && hi > 0) dp[i][j][1] = (dp[i][j][1] + (ps[hi][j][0] - ps[lo-1][j][0] + mod)%mod)%mod;
			lo = max(fa, max(1LL, i - m - j + 2)), hi = i-m;
			//show2(lo, hi);
			if (lo<=hi && hi > 0) assert(j-2-(hi-lo) >= 0),  dp[i][j][1] = (dp[i][j][1] +  (psx[hi][j-1][0] - psx[lo-1][j-2-(hi-lo)][0] + mod)%mod)%mod;
		}
		// Prefix Sum
		ps[i][j][0] = (dp[i][j][0] + ps[i-1][j][0])%mod;
		ps[i][j][1] = (dp[i][j][1] + ps[i-1][j][1])%mod;	
		psx[i][j][0] = (dp[i][j][0] + psx[i-1][j-1][0])%mod;
		psx[i][j][1] = (dp[i][j][1] + psx[i-1][j-1][1])%mod;
		//show2(i, j);
		//show2(dp[i][j][0], dp[i][j][1]);
	}
	print((dp[n+1][k+1][0] + dp[n+1][k+1][1])%mod, '\n');
	
	return 0;
}
