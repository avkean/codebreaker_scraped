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
ll n, m, k;
ll mat[305][305], psr[305][305], psc[305][305], mxr[305][305], mxc[305][305], br[305], ar[305], ac[305], bc[305];
ll dp[4][305][305];

int main()
{
	input3(n, m, k);
	for (ll i=0; i<=n; ++i) for (ll j=0; j<=m; ++j) 
	{
		psr[i][j] = psc[i][j] =  0;
		for (ll x=0; x<4; ++x) dp[x][i][j] = mxr[i][j] = mxc[i][j] = br[i] = ar[i]= ac[j] = bc[j] = -INF;
	}
	for (ll i=1; i<=n; ++i) for (ll j=1; j<=m; ++j)
	{
		input(mat[i][j]);
		psr[i][j] = psr[i][j-1] + mat[i][j];
		psc[i][j] = psc[i-1][j] + mat[i][j];
	}
	vector<ll> temp;
	for (ll i=1; i<=n; ++i) 
	{
		temp.assign(n+1, 0);
		for (ll j=1; j<=m; ++j)
		{
			dp[0][i][j] = max(dp[0][i-1][j], dp[0][i][j-1]);
			for (ll x=1; x<=i; ++x)
			{
				temp[x] = psc[i][j] - psc[x-1][j] + max(0LL, temp[x]);
				dp[0][i][j] = max(dp[0][i][j], temp[x]);
			}
		}
	}
	for (ll i=1; i<=n; ++i) 
	{
		temp.assign(n+1, 0);
		for (ll j=m; j>0; --j)
		{
			dp[1][i][j] = max(dp[1][i-1][j], dp[1][i][j+1]);
			for (ll x=1; x<=i; ++x)
			{
				temp[x] = psc[i][j] - psc[x-1][j] + max(0LL, temp[x]);
				dp[1][i][j] = max(dp[1][i][j], temp[x]);
			}
		}
	}
	
	for (ll i=n; i>0; --i) 
	{
		temp.assign(n+1, 0);
		for (ll j=1; j<=m; ++j)
		{
			dp[2][i][j] = max(dp[2][i+1][j], dp[2][i][j-1]);
			for (ll x=i; x<=n; ++x)
			{
				temp[x] = psc[x][j] - psc[i-1][j] + max(0LL, temp[x]);
				dp[2][i][j] = max(dp[2][i][j], temp[x]);
			}
		}
	}
	for (ll i=n; i>0; --i) 
	{
		temp.assign(n+1, 0);
		for (ll j=m; j>0; --j)
		{
			dp[3][i][j] = max(dp[3][i+1][j], dp[3][i][j+1]);
			for (ll x=i; x<=n; ++x)
			{
				temp[x] = psc[x][j] - psc[i-1][j] + max(0LL, temp[x]);
				dp[3][i][j] = max(dp[3][i][j], temp[x]);
			}
		}
	}
	for (ll i=1; i<=n; ++i) for (ll j=i; j<=n; ++j) 
	{
		ll sum = 0;
		for (ll x=1; x<=m; ++x) 
		{
			sum = psc[j][x] - psc[i-1][x] + max(0LL, sum);
			mxr[i][j] = max(mxr[i][j], sum);
		}
	}
	for (ll i=1; i<=m; ++i) for (ll j=i; j<=m; ++j) 
	{
		ll sum = 0;
		for (ll x=1; x<=n; ++x) 
		{
			sum = psr[x][j] - psr[x][i-1] + max(0LL, sum);
			mxc[i][j] = max(mxc[i][j], sum);
		}
	}
	for (ll i=1; i<=n; ++i) br[i] = max(br[i-1], dp[0][i][m]);
	for (ll i=1; i<=m; ++i) bc[i] = max(bc[i-1], dp[0][n][i]);
	for (ll i=n; i>=0; --i) ar[i] = max(ar[i+1], dp[2][i][m]);
	for (ll i=m; i>=0; --i) ac[i] = max(ac[i+1], dp[3][1][i]);
	if (k==1){ print(dp[0][n][m], '\n');}
	else if (k==2)
	{
		ll ans = LLONG_MIN;
		for (ll i=1; i<n; ++i) ans = max(ans, dp[0][i][m] + dp[2][i+1][m]);
		for (ll i=1; i<m; ++i) ans = max(ans, dp[0][n][i] + dp[1][n][i+1]);
		print(ans, '\n');
	}
	else
	{
		ll ans = LLONG_MIN;
		for (ll i=1; i<n; ++i)
		{
			for (ll j=1; j<m; ++j) ans = max(ans, dp[0][i][m] + dp[2][i+1][j] + dp[3][i+1][j+1]);
			for (ll j=1; j<m; ++j)  ans = max(ans, dp[2][i+1][m] + dp[0][i][j] + dp[1][i][j+1]);
			
		}
		for (ll i=1; i<m; ++i)
		{
			for (ll j=1; j<n; ++j) ans = max(ans, dp[0][n][i] + dp[1][j][i+1] + dp[3][j+1][i+1]);
			for (ll j=1; j<n; ++j)  ans = max(ans, dp[1][n][i+1] + dp[0][j][i] + dp[2][j+1][i]);
		}
		for (ll i=2; i<=n; ++i) for (ll j=i; j<n; ++j) ans = max(ans, br[i-1] + ar[j+1] + mxr[i][j]);
		for (ll i=2; i<=m; ++i) for (ll j=i; j<m; ++j) ans = max(ans, bc[i-1] + ac[j+1]  + mxc[i][j]);
		print(ans, '\n');
	}
	
	
	
	
	return 0;
}

