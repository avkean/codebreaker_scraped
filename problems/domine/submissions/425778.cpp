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
#define input(x) scanf("%lld", &x);
#define input2(x, y) scanf("%lld%lld", &x, &y);
#define input3(x, y, z) scanf("%lld%lld%lld", &x, &y, &z);
#define input4(x, y, z, a) scanf("%lld%lld%lld%lld", &x, &y, &z, &a);
#define print(x, y) printf("%lld%c", x, y);
#define show(x) cerr << #x << " is " << x << endl;
#define show2(x,y) cerr << #x << " is " << x << " " << #y << " is " << y << endl;
#define show3(x,y,z) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << endl;
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
using namespace std;
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
ll const INF = 1e10;
int main()
{
	ll n, x;
	input2(n, x);
	ll dp[n+5][x+5][10];
	ll arr[n+1][5];
	for (ll i=0; i<=n; ++i) for (ll j=0; j<=x; ++j) for (ll mask = 0; mask<8; ++mask) dp[i][j][mask] = -INF;
	for (ll i=1; i<=n; ++i) for (ll j=0; j<3; ++j) input(arr[i][j]);
	dp[0][0][7] = 0;
	ll ans = -INF;
	for (ll i=0; i<=n; ++i)
	{
		for (ll j=0; j<=x; ++j)
		{
			for (ll mask = 0; mask<8; ++mask)
			{
				//show3(i, j, mask);
				// vertical
				if (dp[i][j][mask]==-INF) {continue;}
				if (((mask&1)==0) && ((mask&2)==0 && j+1<=x)) dp[i][j+1][mask|1|2] = max(dp[i][j+1][mask|1|2], dp[i][j][mask] + arr[i][0] + arr[i][1]);
				if (((mask&2)==0) && ((mask&4)==0 && j+1<=x)) dp[i][j+1][mask|2|4] = max(dp[i][j+1][mask|2|4], dp[i][j][mask] + arr[i][1] + arr[i][2]);
				// horizontal
				if (i==n) continue;
				for (ll neww = 0; neww<8; ++neww)
				{
					ll can = 1, counter= 0;
					ll add = 0;
					for (ll k=0; k<3; ++k) {if ((mask&(1<<k)) && neww&(1<<k)) {can = 0; break;} if (neww&(1<<k)) {counter++; add+=arr[i][k] + arr[i+1][k];}}
					if (!can ||counter+j>x ) continue;
					dp[i+1][j+counter][neww] = max(dp[i+1][j+counter][neww], dp[i][j][mask]+add);
				}

			}
		}
	}
	for (ll mask=0; mask<8; ++mask) ans = max(ans, dp[n][x][mask]);
	print(ans, '\n');
	return 0;
}
