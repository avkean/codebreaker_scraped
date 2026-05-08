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

ll h[5005], dp[5005][5005], far[5005];
vector<ll> sep[2];

void solve()
{
	sep[0].clear(); sep[1].clear();
	ll n;
	input(n);
	for (ll i=1; i<=n; ++i) 
	{
		input(h[i]);
		sep[h[i]%2].pb(i);
	}
	for (ll i=1; i<=n; ++i)
	{
		ll idx = 0;
		for (; idx<sep[1-h[i]%2].size(); ++idx) if (abs(h[i]  - h[sep[1-h[i]%2][idx]])!=1 && (sep[1-h[i]%2][idx] > i)) break;
		far[i] = idx;
	}
	for (ll i=1; i<=n; ++i) for (ll j=1; j<=n; ++j) dp[i][j] = 0;
	//for (ll i=1; i<=n; ++i) show(far[i]);
	dp[0][0] = 1;
	for (ll i=0; i<sep[0].size(); ++i) dp[i+1][0] = 1;
	for (ll i=0; i<sep[1].size(); ++i) dp[0][i+1] = 1;
	for (ll i=0; i<sep[0].size(); ++i) for (ll j=0; j<sep[1].size(); ++j)
	{
		if (far[sep[1][j]] >= i+1)  dp[i+1][j+1] = (dp[i+1][j+1] + dp[i+1][j])%mod;
		//show3(i+1, j+1, dp[i+1][j+1]);
		if (far[sep[0][i]] >= j+1)  dp[i+1][j+1] = (dp[i+1][j+1] + dp[i][j+1])%mod;
		//show3(i+1, j+1, dp[i+1][j+1]);
	}
	print(dp[ll(sep[0].size())][ll(sep[1].size())], '\n');

}

int main()
{
	ll t;
	input(t);
	while (t--) solve();
	
	return 0;
}
