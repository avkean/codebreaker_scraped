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

ll const INF = 1e13;
ll dp[205][205][205][2];
ll x[205], t[205];

int main()
{
	ll n, l;
	input2(n, l);
	for (ll i=0; i<=n; ++i) for (ll j=0; j<=n; ++j) for (ll k = 0; k<=n; ++k) dp[i][j][k][0] =  dp[i][j][k][1]= INF;
	x[0] = 0, x[n+1] = l;
	t[0] = t[n+1] = -1;
	for (ll i=1; i<=n; ++i) input(x[i]);
	for (ll i=1; i<=n; ++i) input(t[i]);
	dp[0][0][0][0] = dp[0][0][0][1] = 0;
	for (ll i=0; i<=n; ++i)
	{
		for (ll j=0; j+i <=n; ++j)
		{
			for (ll k = 0; k<=i+j; ++k)
			{
				//show3(i, j, k);
				//show2(dp[i][j][k][0],dp[i][j][k][1]);
				if (i + 1 + j > n) continue;
				// go same direction
				ll tt = dp[i][j][k][0] + x[i+1] - x[i];
				if (tt <= t[i+1]) dp[i+1][j][k+1][0] = min(dp[i+1][j][k+1][0], tt);
				else dp[i+1][j][k][0] = min(dp[i+1][j][k][0], tt);
				tt = dp[i][j][k][1] + x[n+1-j] - x[n-j];
				if (tt <= t[n-j]) dp[i][j+1][k+1][1] = min(dp[i][j+1][k+1][1], tt);
				else dp[i][j+1][k][1] = min(dp[i][j+1][k][1], tt);
				
				// reverse 
				tt = dp[i][j][k][0] + x[i] + (l - x[n-j]);
				if (tt <= t[n-j]) dp[i][j+1][k+1][1] = min(dp[i][j+1][k+1][1], tt);
				else dp[i][j+1][k][1] = min(dp[i][j+1][k][1], tt);
				tt = dp[i][j][k][1] + x[i+1] + (l - x[n-j+1]);
				if (tt <= t[i+1]) dp[i+1][j][k+1][0] = min(dp[i+1][j][k+1][0], tt);
				else dp[i+1][j][k][0] = min(dp[i+1][j][k][0], tt);
			}
		}
	}
	ll ans = 0;
	for (ll i=0; i<=n; ++i) for (ll j=0; j<=n; ++j) for (ll k = 0; k<=n; ++k) for (ll y=0; y<2; ++y) if (dp[i][j][k][y]<INF) ans = max(ans, k);
	print(ans, '\n');
	
	return 0;
}

