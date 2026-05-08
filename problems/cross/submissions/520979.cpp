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


int main()
{
	ll INF = 1e13;
	ll h, w, ans = -INF;
	input2(h, w);
	vector<vector<ll> > nazi(h+5, vector<ll> (w+5, 0));
	vector<vector<ll> > dp1(h+5, vector<ll> (w+5, 0));
	vector<vector<ll> > dp2(h+5, vector<ll> (w+5, 0));
	vector<vector<ll> > dp3(h+5, vector<ll> (w+5, 0));
	vector<vector<ll> > dp4(h+5, vector<ll> (w+5, 0));
	for (ll i=1; i<=h; ++i) for (ll j=1; j<=w; ++j) input(nazi[i][j]);
	for (ll i=1; i<=h; ++i) for (ll j=1; j<=w; ++j) dp1[i][j] = max(dp1[i-1][j], dp1[i][j-1]) + nazi[i][j];
	for (ll i=1; i<=h; ++i) for (ll j=w; j>=1; --j) dp2[i][j] = max(dp2[i-1][j], dp2[i][j+1]) + nazi[i][j];
	for (ll i=h; i>=1; --i) for (ll j=1; j<=w; ++j) dp3[i][j] = max(dp3[i+1][j], dp3[i][j-1]) + nazi[i][j];
	for (ll i=h; i>=1; --i) for (ll j=w; j>=1; --j) dp4[i][j] = max(dp4[i+1][j], dp4[i][j+1]) + nazi[i][j];
	for (ll i=1; i<=w; ++i)
	{
		ll le1 = -INF, ri1 = -INF, le = -INF, ri = -INF;
		vector<ll> dp(h+5, -INF), ps(h+5, 0), lea(h+5, -INF), ria(h+5, -INF);
		for (ll j=1;j<=h; ++j) ps[j] = ps[j-1] + nazi[j][i];
		for (ll j=1; j<=h; ++j)
		{
			lea[j] = max(lea[j-1], dp1[j][i-1] - ps[j-1]);
			ria[j] = max(ria[j-1], dp2[j][i+1] - ps[j-1]);
			le1= max(le1, dp1[j][i-1]);
			ri1 = max(ri1, dp2[j][i+1]);
			dp[j] = max(dp[j-1], max(lea[j] + ri1, ria[j] + le1));
		}
		le1 = -INF, ri1 = -INF, le = -INF, ri = -INF;
		ll ans2 = -INF;
		for (ll j=h; j>=1; --j)
		{
			// nazi shit 
			ans = max(ans, dp1[j][i-1] + dp4[j][i+1] + le + ria[j-1]);
			ans = max(ans, dp3[j][i-1] + dp2[j][i+1] + ri + lea[j-1]);
			// normal case
			le = max(le, dp3[j][i-1] + ps[j]);
			ri = max(ri, dp4[j][i+1] + ps[j]);
			le1= max(le1, dp3[j][i-1]);
			ri1 = max(ri1, dp4[j][i+1]);
			ans2 = max(ans2, max(le + ri1, ri + le1));
			//ans = max(ans, ans2 + dp[j-1]);
		}
	}
	print(ans, '\n');
	
	return 0;
}

