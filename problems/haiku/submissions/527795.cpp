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
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;

ll n, x, y ,z, dp[45][300005] ,ans = 1;
ll const mod = 1e9 + 7;


int main()
{
	input4(n, x, y,z);
	ll k = x + y + z;
	fill(dp[0], dp[0] + (1LL << (k)), 0);
	dp[0][0] = 1;
	for (ll i=0; i<n; ++i) 
	{
		ans = (ans * 10)%mod;
		fill(dp[i+1], dp[i+1] + (1LL << (k)), 0);
		for (ll j=0; j<(1LL << (k)); ++j)
		{
			ll bit = j;
			for (ll now=1; now<=10; ++now)
			{
				bit =( bit << 1);
				if (now==1) bit++;
				bit&= ((1LL << k) - 1);
				if ((bit&(1LL << (z-1))) && (bit&(1LL << (z+y-1))) && (bit&(1LL << (z+y+x-1)))) continue;
				dp[i+1][bit] = (dp[i+1][bit] + dp[i][j])%mod;
			}
		}
	}
	for (ll i=0; i<(1LL << k); ++i) ans = (ans - dp[n][i] + mod)%mod; // PIE
	print(ans, '\n');
}

